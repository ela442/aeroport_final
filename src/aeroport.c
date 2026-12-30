#include "aeroport.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

int convertir_entier_aeroport(char *texte)
{
    int i = 0;
    int nombre = 0;
    int signe = 1;

    if (texte[0] == '-')
    {
        signe = -1;
        i = 1;
    }

    for (; texte[i] != '\0'; i++)
        nombre = nombre * 10 + signe * (texte[i] - '0');

    return nombre;
}

int entier_positif_aeroport(char *texte, int maximum)
{
    int i;
    int chiffre;
    int nombre = 0;

    if (texte[0] == '\0')
        return 0;

    for (i = 0; texte[i] != '\0'; i++)
    {
        if (texte[i] < '0' || texte[i] > '9')
            return 0;

        chiffre = texte[i] - '0';

        if (nombre > maximum / 10 ||
            (nombre == maximum / 10 && chiffre > maximum % 10))
            return 0;

        nombre = nombre * 10 + chiffre;
    }

    return 1;
}

int texte_aeroport_valide(char *s, int taille)
{
    int i;

    for (i = 0; i < taille; i++)
    {
        if (s[i] == '\0')
        {
            if (i == 0)
                return 0;

            return 1;
        }

        if (s[i] == '\t' || s[i] == '\r' || s[i] == '\n')
            return 0;
    }

    return 0;
}

int aeroport_valide(aeroport a)
{
    if (a.statut != 0 && a.statut != 1)
        return 0;

    if (a.id == -1 || a.capacite < 0)
        return 0;

    if (texte_aeroport_valide(a.code, sizeof(a.code)) == 0)
        return 0;

    if (strlen(a.code) != 3 || strchr(a.code, ' ') != NULL)
        return 0;

    if (texte_aeroport_valide(a.nom, sizeof(a.nom)) == 0)
        return 0;

    if (texte_aeroport_valide(a.ville, sizeof(a.ville)) == 0)
        return 0;

    if (texte_aeroport_valide(a.pays, sizeof(a.pays)) == 0)
        return 0;

    if (texte_aeroport_valide(a.type, sizeof(a.type)) == 0)
        return 0;

    if (strcmp(a.type, "National") == 0 ||
        strcmp(a.type, "International") == 0)
        return 1;

    return 0;
}

int espace_aeroport(char c)
{
    return c == ' ' || c == '\t' || c == '\r' ||
           c == '\n' || c == '\v' || c == '\f';
}

int lire_nombre_aeroport(char *ligne, int *pos, int *nombre)
{
    int signe = 1;
    int longueur = 0;
    int chiffres = 0;
    int chiffre;
    int limite = -INT_MAX;

    *nombre = 0;

    while (espace_aeroport(ligne[*pos]) == 1)
        (*pos)++;

    if (ligne[*pos] == '-' || ligne[*pos] == '+')
    {
        if (ligne[*pos] == '-')
        {
            signe = -1;
            limite = INT_MIN;
        }

        (*pos)++;
        longueur++;
    }

    while (ligne[*pos] >= '0' &&
           ligne[*pos] <= '9' &&
           longueur < 10)
    {
        chiffre = ligne[*pos] - '0';

        if (*nombre < limite / 10 ||
            (*nombre == limite / 10 && chiffre > -(limite % 10)))
            return 0;

        *nombre = *nombre * 10 - chiffre;

        (*pos)++;
        longueur++;
        chiffres++;
    }

    if (chiffres == 0)
        return 0;

    if (signe == 1)
        *nombre = -*nombre;

    return 1;
}

int separateur_aeroport(char *ligne, int *pos, int tabulation)
{
    if (ligne[*pos] == '\t' ||
        (tabulation == 0 && ligne[*pos] == ' '))
    {
        (*pos)++;
        return 1;
    }

    return 0;
}

int lire_champ_aeroport(char *ligne, int *pos,
                       char *champ, int taille, int tabulation)
{
    int i = 0;

    if (tabulation == 0)
    {
        while (espace_aeroport(ligne[*pos]) == 1)
            (*pos)++;
    }

    while (ligne[*pos] != '\0' && i < taille - 1)
    {
        if (tabulation == 1 && ligne[*pos] == '\t')
            break;

        if (tabulation == 0 &&
            espace_aeroport(ligne[*pos]) == 1)
            break;

        champ[i] = ligne[*pos];
        i++;
        (*pos)++;
    }

    champ[i] = '\0';

    if (i == 0)
        return 0;

    return 1;
}

int lire_format_aeroport(char *ligne, aeroport *a,
                        int tabulation, int *id,
                        int *capacite, int *pos)
{
    *pos = 0;

    if (lire_nombre_aeroport(ligne, pos, id) == 0 ||
        separateur_aeroport(ligne, pos, tabulation) == 0 ||
        lire_champ_aeroport(ligne, pos, a->code,
                           sizeof(a->code), tabulation) == 0 ||
        separateur_aeroport(ligne, pos, tabulation) == 0 ||
        lire_champ_aeroport(ligne, pos, a->nom,
                           sizeof(a->nom), tabulation) == 0 ||
        separateur_aeroport(ligne, pos, tabulation) == 0 ||
        lire_champ_aeroport(ligne, pos, a->ville,
                           sizeof(a->ville), tabulation) == 0 ||
        separateur_aeroport(ligne, pos, tabulation) == 0 ||
        lire_champ_aeroport(ligne, pos, a->pays,
                           sizeof(a->pays), tabulation) == 0 ||
        separateur_aeroport(ligne, pos, tabulation) == 0 ||
        lire_nombre_aeroport(ligne, pos, capacite) == 0)
        return 0;

    if (ligne[*pos] != '\0' &&
        strchr(" \t\r\n", ligne[*pos]) == NULL)
        return 0;

    return 1;
}

int lire_aeroport(FILE *f, aeroport *a, char *original)
{
    char ligne[256];
    int id, capacite;
    int pos;

    if (fgets(ligne, sizeof(ligne), f) == NULL)
    {
        if (ferror(f) != 0)
            return -1;

        return 0;
    }

    if (strlen(ligne) == sizeof(ligne) - 1)
        return -1;

    if (lire_format_aeroport(ligne, a, 1, &id,
                             &capacite, &pos) == 0)
    {
        if (lire_format_aeroport(ligne, a, 0, &id,
                                 &capacite, &pos) == 0)
            return -1;
    }

    if (capacite < 0)
        return -1;

    while (espace_aeroport(ligne[pos]) == 1)
        pos++;

    if (ligne[pos] == '\0')
        strcpy(a->type, "National");
    else
    {
        if (lire_champ_aeroport(ligne, &pos, a->type,
                               sizeof(a->type), 0) == 0)
            return -1;

        while (espace_aeroport(ligne[pos]) == 1)
            pos++;

    }

    /* Les anciens fichiers ne contiennent pas de statut. */
    a->statut = 1;
    if (ligne[pos] != '\0')
    {
        if (ligne[pos] != '0' && ligne[pos] != '1')
            return -1;

        a->statut = ligne[pos] - '0';
        pos++;
        while (espace_aeroport(ligne[pos]) == 1)
            pos++;
        if (ligne[pos] != '\0')
            return -1;
    }

    if (original != NULL)
        strcpy(original, ligne);

    a->id = id;
    a->capacite = capacite;

    if (aeroport_valide(*a) == 1)
        return 1;

    return -1;
}

int ecrire_aeroport(FILE *f, aeroport a)
{
    if (strchr(a.nom, ' ') != NULL ||
        strchr(a.ville, ' ') != NULL ||
        strchr(a.pays, ' ') != NULL)
    {
        return fprintf(f, "%d\t%s\t%s\t%s\t%s\t%d\t%s\t%d\n",
                       a.id, a.code, a.nom, a.ville,
                       a.pays, a.capacite, a.type, a.statut) > 0;
    }

    return fprintf(f, "%d %s %s %s %s %d %s %d\n",
                   a.id, a.code, a.nom, a.ville,
                   a.pays, a.capacite, a.type, a.statut) > 0;
}

int enregistrer_aeroport(char *fichier, int id,
                         aeroport *nouveau)
{
    char temporaire[4096];
    char ligne[256];
    aeroport a;

    int trouve = 0;
    int ok = 1;
    int lecture;
    int longueur;

    FILE *f;
    FILE *sortie;

    if (nouveau != NULL && aeroport_valide(*nouveau) == 0)
        return 0;

    longueur = snprintf(temporaire, sizeof(temporaire),
                        "%s.tmp", fichier);

    if (longueur < 0 ||
        longueur >= (int)sizeof(temporaire))
        return 0;

    f = fopen(fichier, "r");

    if (f == NULL)
    {
        if (id != -1 || errno != ENOENT)
            return 0;
    }

    sortie = fopen(temporaire, "wx");

    if (sortie == NULL)
    {
        if (f != NULL)
            fclose(f);

        return 0;
    }

    while (ok == 1 && f != NULL)
    {
        lecture = lire_aeroport(f, &a, ligne);

        if (lecture == -1)
            ok = 0;

        if (lecture != 1)
            break;

        if (a.id == id)
        {
            if (trouve == 1)
                ok = 0;

            else if (nouveau != NULL)
                ok = ecrire_aeroport(sortie, *nouveau);

            trouve = 1;
        }
        else
        {
            if (nouveau != NULL)
            {
                if (a.id == nouveau->id ||
                    g_ascii_strcasecmp(a.code,
                                       nouveau->code) == 0)
                {
                    ok = 0;
                    break;
                }
            }

            if (fputs(ligne, sortie) == EOF)
                ok = 0;

            else if (strchr(ligne, '\n') == NULL)
            {
                if (fputc('\n', sortie) == EOF)
                    ok = 0;
            }
        }
    }

    if (f != NULL && fclose(f) != 0)
        ok = 0;

    if (ok == 1 && id == -1 && nouveau != NULL)
        trouve = ecrire_aeroport(sortie, *nouveau);

    if (fclose(sortie) != 0)
        ok = 0;

    if (ok == 1 && trouve == 1 &&
        rename(temporaire, fichier) == 0)
        return 1;

    remove(temporaire);

    return 0;
}

int ajouter_aeroport(char *fichier, aeroport a)
{
    return enregistrer_aeroport(fichier, -1, &a);
}

int modifier_aeroport(char *fichier, int id,
                      aeroport nouveau)
{
    if (id == -1)
        return 0;

    return enregistrer_aeroport(fichier, id, &nouveau);
}

int supprimer_aeroport(char *fichier, int id)
{
    if (id == -1)
        return 0;

    return enregistrer_aeroport(fichier, id, NULL);
}

aeroport chercher_dans_fichier_aeroport(char *fichier,
                                      int id, char *code)
{
    aeroport a;
    aeroport absent = {0};

    FILE *f;

    absent.id = -1;

    f = fopen(fichier, "r");

    if (f == NULL)
        return absent;

    while (lire_aeroport(f, &a, NULL) == 1)
    {
        if ((code == NULL && a.id == id) ||
            (code != NULL &&
             g_ascii_strcasecmp(a.code, code) == 0))
        {
            fclose(f);
            return a;
        }
    }

    fclose(f);

    return absent;
}

aeroport chercher_aeroport(char *fichier, int id)
{
    return chercher_dans_fichier_aeroport(fichier,
                                         id, NULL);
}

aeroport chercher_code(char *fichier, char *code)
{
    return chercher_dans_fichier_aeroport(fichier,
                                         -1, code);
}

int aeroport_deja_affiche(GtkListStore *liste, aeroport a)
{
    GtkTreeModel *modele = GTK_TREE_MODEL(liste);
    GtkTreeIter ligne;

    gboolean existe;

    existe = gtk_tree_model_get_iter_first(modele,
                                           &ligne);

    while (existe)
    {
        char *id;
        char *code;
        int doublon;

        gtk_tree_model_get(modele, &ligne,
                           0, &id, 1, &code, -1);

        doublon = convertir_entier_aeroport(id) == a.id ||
                  g_ascii_strcasecmp(code, a.code) == 0;

        g_free(id);
        g_free(code);

        if (doublon == 1)
            return 1;

        existe = gtk_tree_model_iter_next(modele,
                                          &ligne);
    }

    return 0;
}

void ajouter_ligne_aeroport(GtkListStore *liste,
                           aeroport a)
{
    GtkTreeIter ligne;

    char id[16];
    char capacite[16];

    if (aeroport_deja_affiche(liste, a) == 1)
        return;

    snprintf(id, sizeof(id), "%d", a.id);

    snprintf(capacite, sizeof(capacite),
             "%d", a.capacite);

    gtk_list_store_append(liste, &ligne);

    gtk_list_store_set(liste, &ligne,
                       0, id,
                       1, a.code,
                       2, a.nom,
                       3, a.ville,
                       4, a.pays,
                       5, capacite,
                       6, a.type,
                       7, a.statut ? "Ouvert" : "Fermé",
                       -1);
}

int rechercher_ville(char *fichier, char *ville,
                     GtkListStore *liste)
{
    aeroport a;

    int lecture;
    int nombre = 0;
    int trouve;

    char *mot = NULL;
    char *nom;

    FILE *f;

    if (liste != NULL)
        gtk_list_store_clear(liste);

    f = fopen(fichier, "r");

    if (f == NULL)
    {
        if (errno == ENOENT)
            return 0;

        return -1;
    }

    if (ville != NULL && liste != NULL)
        mot = g_utf8_casefold(ville, -1);

    while (1)
    {
        lecture = lire_aeroport(f, &a, NULL);

        if (lecture != 1)
            break;

        trouve = 1;

        if (ville != NULL)
        {
            if (liste != NULL)
            {
                nom = g_utf8_casefold(a.ville, -1);

                trouve = strstr(nom, mot) != NULL;

                g_free(nom);
            }
            else
            {
                trouve = strcmp(a.ville, ville) == 0;
            }
        }

        if (trouve == 0)
            continue;

        if (liste != NULL)
            ajouter_ligne_aeroport(liste, a);
        else
            printf("%d %s %s %s %s %d %s %s\n",
                   a.id, a.code, a.nom, a.ville,
                   a.pays, a.capacite, a.type, a.statut ? "Ouvert" : "Fermé");

        nombre++;
    }

    g_free(mot);
    fclose(f);

    if (lecture < 0)
        return -1;

    if (liste != NULL)
        return gtk_tree_model_iter_n_children(
                   GTK_TREE_MODEL(liste), NULL);

    return nombre;
}

int afficher_aeroport(char *fichier, GtkListStore *liste)
{
    return rechercher_ville(fichier, NULL, liste);
}

int filtrer_aeroports(char *fichier, GtkListStore *liste,
                     char *texte, char *type, char *pays)
{
    GtkTreeModel *modele = GTK_TREE_MODEL(liste);
    GtkTreeIter ligne;
    gboolean existe;

    aeroport resultat = {0};

    char *mot = g_strdup(texte);
    char *caractere;

    int chiffres = 1;
    int nombre;

    resultat.id = -1;

    g_strstrip(mot);

    if (mot[0] == '\0')
        chiffres = 0;

    for (caractere = mot;
         *caractere != '\0';
         caractere++)
    {
        if (*caractere < '0' || *caractere > '9')
        {
            chiffres = 0;
            break;
        }
    }

    if (chiffres == 1)
    {
        gtk_list_store_clear(liste);

        if (entier_positif_aeroport(mot, INT_MAX) == 1)
            resultat = chercher_aeroport(
                fichier, convertir_entier_aeroport(mot));
    }
    else
    {
        if (mot[0] == '\0')
            nombre = afficher_aeroport(fichier, liste);
        else
            nombre = rechercher_ville(fichier, mot, liste);

        if (nombre < 0)
        {
            g_free(mot);
            return -1;
        }

        if (strlen(mot) == 3)
            resultat = chercher_code(fichier, mot);
    }

    g_free(mot);

    if (resultat.id != -1)
        ajouter_ligne_aeroport(liste, resultat);

    existe = gtk_tree_model_get_iter_first(modele,
                                           &ligne);

    while (existe)
    {
        char *pays_ligne;
        char *type_ligne;

        int garder = 1;

        gtk_tree_model_get(modele, &ligne,
                           4, &pays_ligne,
                           6, &type_ligne,
                           -1);

        if (type != NULL &&
            strcmp(type, type_ligne) != 0)
            garder = 0;

        if (pays != NULL &&
            strcmp(pays, pays_ligne) != 0)
            garder = 0;

        g_free(pays_ligne);
        g_free(type_ligne);

        if (garder == 1)
            existe = gtk_tree_model_iter_next(modele, &ligne);
        else
            existe = gtk_list_store_remove(liste, &ligne);
    }

    return gtk_tree_model_iter_n_children(modele, NULL);
}

int date_affectation_valide(char *date)
{
    int i, jour, mois, annee;

    if (strlen(date) != 10 || date[2] != '/' || date[5] != '/')
        return 0;

    for (i = 0; i < 10; i++)
        if (i != 2 && i != 5 && (date[i] < '0' || date[i] > '9'))
            return 0;

    jour = (date[0] - '0') * 10 + date[1] - '0';
    mois = (date[3] - '0') * 10 + date[4] - '0';
    annee = convertir_entier_aeroport(date + 6);
    return g_date_valid_dmy(jour, mois, annee);
}

/* 1 : ligne valide, 0 : fin du fichier, -1 : erreur. */
int lire_affectation(FILE *f, affectation_ae *v)
{
    char ligne[100];
    int pos = 0;

    if (fgets(ligne, sizeof ligne, f) == NULL)
        return ferror(f) ? -1 : 0;

    if (!lire_nombre_aeroport(ligne, &pos, &v->id_vol) || v->id_vol <= 0 ||
        !separateur_aeroport(ligne, &pos, 0) ||
        !lire_champ_aeroport(ligne, &pos, v->depart, 4, 0) ||
        !separateur_aeroport(ligne, &pos, 0) ||
        !lire_champ_aeroport(ligne, &pos, v->arrivee, 4, 0) ||
        !separateur_aeroport(ligne, &pos, 0) ||
        !lire_champ_aeroport(ligne, &pos, v->date, 11, 0))
        return -1;

    while (espace_aeroport(ligne[pos]))
        pos++;

    if (ligne[pos] != '\0' || strlen(ligne) == sizeof ligne - 1 ||
        !date_affectation_valide(v->date) ||
        !verifierAffectation(v->depart, v->arrivee))
        return -1;

    return 1;
}

int verifierAffectation(char *depart, char *arrivee)
{
    if (depart == NULL || arrivee == NULL ||
        strlen(depart) != 3 || strlen(arrivee) != 3)
        return 0;

    return g_ascii_strcasecmp(depart, arrivee) != 0;
}

/* NULL signifie que tous les contrôles ont réussi. */
char *erreur_affectation(char *fichier, affectation_ae v)
{
    aeroport depart, arrivee;
    affectation_ae x;
    FILE *f;
    int lecture;

    if (v.id_vol <= 0)
        return "Saisissez un identifiant de vol positif.";
    if (!texte_aeroport_valide(v.date, sizeof v.date) || !date_affectation_valide(v.date))
        return "Date invalide. Utilisez le format JJ/MM/AAAA.";
    if (!texte_aeroport_valide(v.depart, sizeof v.depart) ||
        !texte_aeroport_valide(v.arrivee, sizeof v.arrivee) ||
        !verifierAffectation(v.depart, v.arrivee))
        return "Choisissez deux aéroports différents.";

    depart = chercher_code("aeroports.txt", v.depart);
    arrivee = chercher_code("aeroports.txt", v.arrivee);
    if (depart.id == -1 || arrivee.id == -1)
        return "Aéroport introuvable.";
    if (!depart.statut || !arrivee.statut)
        return "Un des aéroports est fermé.";

    f = fopen(fichier, "r");
    if (f == NULL && errno != ENOENT)
        return "Impossible de lire les affectations.";
    if (f != NULL)
    {
        while ((lecture = lire_affectation(f, &x)) == 1)
        {
            if (x.id_vol == v.id_vol)
            {
                fclose(f);
                return "Ce vol est déjà affecté.";
            }
        }
        fclose(f);
        if (lecture < 0)
            return "Fichier des affectations invalide.";
    }

    if (!verifier_capacite(fichier, v.depart, v.date))
        return "Capacité journalière atteinte au départ.";
    if (!verifier_capacite(fichier, v.arrivee, v.date))
        return "Capacité journalière atteinte à l’arrivée.";
    return NULL;
}

int affecter_aeroports(char *fichier, affectation_ae v)
{
    FILE *f;
    int ok;

    if (erreur_affectation(fichier, v) != NULL)
        return 0;

    f = fopen(fichier, "a+");
    if (f == NULL)
        return 0;

    /* Séparer aussi une ancienne ligne sans retour final. */
    int dernier = '\n';
    int caractere;
    rewind(f);
    while ((caractere = fgetc(f)) != EOF)
        dernier = caractere;

    ok = !ferror(f);
    if (ok && dernier != '\n')
        ok = fprintf(f, "\n") > 0;
    if (ok)
        ok = fprintf(f, "%d %s %s %s\n", v.id_vol, v.depart, v.arrivee, v.date) > 0;
    if (fclose(f) != 0)
        return 0;
    return ok;
}

/* Comparer les dates sous la forme AAAAMMJJ. Les deux bornes sont incluses. */
int statistiques_periode_ae(char *fichier, char *code, int debut, int fin,
                            int *departs, int *arrivees)
{
    affectation_ae v;
    int lecture, date, jour, mois;
    FILE *f;

    *departs = 0;
    *arrivees = 0;
    if (debut > fin)
        return 0;

    f = fopen(fichier, "r");
    if (f == NULL)
        return errno == ENOENT;

    while ((lecture = lire_affectation(f, &v)) == 1)
    {
        jour = (v.date[0] - '0') * 10 + v.date[1] - '0';
        mois = (v.date[3] - '0') * 10 + v.date[4] - '0';
        date = convertir_entier_aeroport(v.date + 6) * 10000 + mois * 100 + jour;
        if (date >= debut && date <= fin)
        {
            if (g_ascii_strcasecmp(v.depart, code) == 0)
                (*departs)++;
            if (g_ascii_strcasecmp(v.arrivee, code) == 0)
                (*arrivees)++;
        }
    }
    fclose(f);
    return lecture == 0;
}

/* Conserver l'affichage console sur toute la période. */
void statistiques_aeroport(char *fichier, char *code)
{
    int nb_depart, nb_arrivee;
    if (!statistiques_periode_ae(fichier, code, 0, 99991231, &nb_depart, &nb_arrivee))
        return;

    printf("Statistiques de l'aeroport %s\n", code);

    printf("Nombre de departs : %d\n", nb_depart);

    printf("Nombre d'arrivees : %d\n", nb_arrivee);

    printf("Nombre total : %d\n", nb_depart + nb_arrivee);
}

int compter_vols_jour(char *fichier, char *code, char *date)
{
    affectation_ae v;

    int nb = 0;

    FILE *f;

    f = fopen(fichier, "r");

    if (f == NULL)
        return errno == ENOENT ? 0 : -1;

    int lecture;
    while ((lecture = lire_affectation(f, &v)) == 1)
    {
        if (strcmp(v.date, date) == 0 &&
            (g_ascii_strcasecmp(v.depart, code) == 0 ||
             g_ascii_strcasecmp(v.arrivee, code) == 0))
            nb++;
    }
    fclose(f);
    if (lecture < 0)
        return -1;

    return nb;
}

int verifier_capacite(char *fichier, char *code, char *date)
{
    aeroport a;
    int nb;

    a = chercher_code("aeroports.txt", code);

    if (a.id == -1)
        return 0;

    nb = compter_vols_jour(fichier, code, date);

    if (nb < 0 || nb >= a.capacite)
        return 0;

    return 1;
}
