#include "aeroport.h"
#include <assert.h>
#include <string.h>

/* Executer dans le dossier temporaire de make test-aeroport. */
int main(void)
{
    char fichier[] = "aeroports.txt";
    aeroport a = {22, 1, "TUN", "Tunis Carthage", "Tunis", "Tunisie", "National", 1};
    aeroport b = {23, 2, "CDG", "Charles de Gaulle", "Roissy en France", "France", "International", 1};
    affectation_ae v = {1, "TUN", "CDG", "19/12/2026"};
    FILE *f;
    GtkListStore *liste = gtk_list_store_new(8, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    GtkTreeModel *modele = GTK_TREE_MODEL(liste);
    GtkTreeIter ligne;
    char *valeur;
    const char *attendu[] = {"23", "CDG", "Charles de Gaulle", "Roissy en France",
                             "France", "2", "International", "Ouvert"};
    assert(afficher_aeroport(fichier, liste) == 1);
    assert(chercher_aeroport(fichier, 21).capacite == 123);
    assert(chercher_code(fichier, "are").id == 21);
    assert(strcmp(chercher_aeroport(fichier, 21).type, "National") == 0);
    assert(chercher_aeroport(fichier, 21).statut == 1);
    f = fopen("ancien.txt", "w");
    assert(f);
    fputs("12 ela carthage tunis tunis 47 International\n", f);
    fclose(f);
    assert(chercher_code("ancien.txt", "ela").statut == 1);
    a.statut = 2;
    assert(!ajouter_aeroport(fichier, a));
    a.statut = 1;
    strcpy(a.type, "Autre");
    assert(!ajouter_aeroport(fichier, a));
    strcpy(a.type, "National");
    assert(ajouter_aeroport(fichier, a));
    assert(afficher_aeroport(fichier, liste) == 2);
    aeroport essai = {22, 10, "ORY", "Orly", "Paris", "France", "National", 1};
    assert(!ajouter_aeroport(fichier, essai)); /* Meme ID, autre code. */
    essai.id = 24;
    strcpy(essai.code, "tun");
    assert(!ajouter_aeroport(fichier, essai)); /* Meme code, autre casse. */
    strcpy(essai.code, "ORY");
    strcpy(essai.pays, "Zone 3");
    assert(ajouter_aeroport("compose.txt", essai));
    assert(strcmp(chercher_aeroport("compose.txt", 24).pays, "Zone 3") == 0);
    assert(ajouter_aeroport(fichier, b));
    /* Les recherches ne doivent changer aucun octet du fichier. */
    char *avant, *apres;
    gsize taille_avant, taille_apres;
    assert(g_file_get_contents(fichier, &avant, &taille_avant, NULL));
    assert(filtrer_aeroports(fichier, liste, "22", NULL, NULL) == 1);
    assert(gtk_tree_model_get_iter_first(modele, &ligne));
    gtk_tree_model_get(modele, &ligne, 1, &valeur, -1);
    assert(strcmp(valeur, "TUN") == 0);
    g_free(valeur);
    assert(filtrer_aeroports(fichier, liste, "  cdG ", NULL, NULL) == 1);
    assert(gtk_tree_model_get_iter_first(modele, &ligne));
    gtk_tree_model_get(modele, &ligne, 0, &valeur, -1);
    assert(strcmp(valeur, "23") == 0);
    g_free(valeur);
    assert(filtrer_aeroports(fichier, liste, "TUNIS", NULL, NULL) == 2);
    assert(filtrer_aeroports(fichier, liste, "tun", NULL, NULL) == 2);
    assert(filtrer_aeroports(fichier, liste, "issy en", NULL, NULL) == 1);
    assert(filtrer_aeroports(fichier, liste, "", "National", NULL) == 2);
    assert(filtrer_aeroports(fichier, liste, "", "International", NULL) == 1);
    assert(filtrer_aeroports(fichier, liste, "tun", "National", "Tunisie") == 1);
    assert(filtrer_aeroports(fichier, liste, "23", "National", NULL) == 0);
    assert(filtrer_aeroports(fichier, liste, "CDG", NULL, "Tunisie") == 0);
    assert(filtrer_aeroports(fichier, liste, "999", NULL, NULL) == 0);
    assert(filtrer_aeroports(fichier, liste, "XYZ", NULL, NULL) == 0);
    assert(filtrer_aeroports(fichier, liste, "Inconnue", NULL, NULL) == 0);
    assert(gtk_tree_model_iter_n_children(modele, NULL) == 0);
    assert(filtrer_aeroports(fichier, liste, "", NULL, NULL) == 3);
    assert(g_file_get_contents(fichier, &apres, &taille_apres, NULL));
    assert(taille_avant == taille_apres && memcmp(avant, apres, taille_avant) == 0);
    g_free(avant);
    g_free(apres);

    assert(!ajouter_aeroport(fichier, a));
    assert(!modifier_aeroport(fichier, 22, b));
    assert(!modifier_aeroport(fichier, 99, a));
    assert(!supprimer_aeroport(fichier, 99));
    assert(strcmp(chercher_code(fichier, "CDG").ville, b.ville) == 0);
    assert(strcmp(chercher_code(fichier, "CDG").type, "International") == 0);
    assert(afficher_aeroport(fichier, liste) == 3);
    assert(afficher_aeroport(fichier, liste) == 3);
    assert(gtk_tree_model_iter_n_children(modele, NULL) == 3);
    assert(gtk_tree_model_iter_nth_child(modele, &ligne, NULL, 2));
    for (int i = 0; i < 8; i++) {
        gtk_tree_model_get(modele, &ligne, i, &valeur, -1);
        assert(strcmp(valeur, attendu[i]) == 0);
        g_free(valeur);
    }
    f = fopen("doublons.txt", "w");
    assert(f);
    fputs("1 TUN Tunis Tunis Tunisie 10\n"
          "1 CDG Paris Paris France 20\n"
          "2 TUN Tunis Tunis Tunisie 30\n", f);
    fclose(f);
    assert(afficher_aeroport("doublons.txt", liste) == 1);
    assert(gtk_tree_model_get_iter_first(modele, &ligne));
    gtk_tree_model_get(modele, &ligne, 6, &valeur, -1);
    assert(strcmp(valeur, "National") == 0);
    g_free(valeur);

    rechercher_ville(fichier, NULL, NULL);
    rechercher_ville(fichier, "Tunis", NULL);
    /* Affectations isolées des données du projet et du module Vols. */
    affectation_ae trajet = {10, "TUN", "CDG", "29/02/2028"};
    char routes[] = "trajets.txt";
    assert(!verifierAffectation("tun", "TUN"));
    assert(!verifierAffectation(NULL, "TUN"));
    trajet.id_vol = 0;
    assert(!affecter_aeroports(routes, trajet));
    trajet.id_vol = 10;
    strcpy(trajet.date, "29/02/2027");
    assert(!affecter_aeroports(routes, trajet));
    strcpy(trajet.date, "31/04/2028");
    assert(!affecter_aeroports(routes, trajet));
    strcpy(trajet.date, "2028-04-30");
    assert(!affecter_aeroports(routes, trajet));
    strcpy(trajet.date, "29/02/2028");
    strcpy(trajet.arrivee, "tun");
    assert(!affecter_aeroports(routes, trajet));
    strcpy(trajet.arrivee, "XYZ");
    assert(!affecter_aeroports(routes, trajet));
    strcpy(trajet.arrivee, "CDG");
    b.statut = 0;
    assert(modifier_aeroport(fichier, 23, b));
    assert(!affecter_aeroports(routes, trajet));
    b.statut = 1;
    assert(modifier_aeroport(fichier, 23, b));
    a.statut = 0;
    assert(modifier_aeroport(fichier, 22, a));
    assert(!affecter_aeroports(routes, trajet));
    a.statut = 1;
    assert(modifier_aeroport(fichier, 22, a));
    assert(affecter_aeroports(routes, trajet));
    assert(compter_vols_jour(routes, "tun", trajet.date) == 1);
    assert(compter_vols_jour(routes, "CDG", trajet.date) == 1);
    trajet.id_vol = 11;
    assert(!affecter_aeroports(routes, trajet)); /* Départ complet. */
    strcpy(trajet.depart, "CDG");
    strcpy(trajet.arrivee, "TUN");
    assert(!affecter_aeroports(routes, trajet)); /* Arrivée complète. */
    strcpy(trajet.date, "01/03/2028");
    trajet.id_vol = 10;
    assert(!affecter_aeroports(routes, trajet)); /* ID déjà utilisé. */
    trajet.id_vol = 11;
    assert(affecter_aeroports(routes, trajet));
    f = fopen("incomplet.txt", "w");
    assert(f);
    fputs("12 TUN CDG 01/04/2028", f);
    fclose(f);
    assert(affecter_aeroports("incomplet.txt", trajet));
    assert(compter_vols_jour("incomplet.txt", "CDG", trajet.date) == 1);
    f = fopen("incorrect.txt", "w");
    assert(f);
    fputs("ligne incorrecte\n", f);
    fclose(f);
    assert(!affecter_aeroports("incorrect.txt", trajet));
    assert(!affecter_aeroports("absent/routes.txt", trajet));
    assert(verifierAffectation("TUN", "CDG"));
    assert(!verifierAffectation("TUN", "TUN"));
    assert(affecter_aeroports("vols.txt", v));
    assert(!affecter_aeroports("vols.txt", v));
    assert(compter_vols_jour("vols.txt", "TUN", v.date) == 1);
    assert(!verifier_capacite("vols.txt", "TUN", v.date));
    /* Les deux dates limites sont incluses, même entre deux mois. */
    int departs, arrivees;
    assert(statistiques_periode_ae(routes, "tun", 20280229, 20280301, &departs, &arrivees));
    assert(departs == 1 && arrivees == 1);
    assert(statistiques_periode_ae(routes, "CDG", 20280229, 20280229, &departs, &arrivees));
    assert(departs == 0 && arrivees == 1);
    assert(statistiques_periode_ae(routes, "TUN", 20280302, 20290101, &departs, &arrivees));
    assert(departs == 0 && arrivees == 0);
    assert(!statistiques_periode_ae(routes, "TUN", 20280301, 20280229, &departs, &arrivees));
    assert(!statistiques_periode_ae("incorrect.txt", "TUN", 20280101, 20281231, &departs, &arrivees));
    assert(statistiques_periode_ae("vide.txt", "TUN", 20280101, 20281231, &departs, &arrivees));
    assert(departs == 0 && arrivees == 0);
    statistiques_aeroport("vols.txt", "CDG");
    a.statut = 0;
    a.capacite = 20;
    strcpy(a.type, "International");
    assert(modifier_aeroport(fichier, 22, a));
    assert(chercher_aeroport(fichier, 22).capacite == 20);
    assert(strcmp(chercher_aeroport(fichier, 22).type, "International") == 0);
    assert(chercher_code(fichier, "TUN").statut == 0);
    assert(filtrer_aeroports(fichier, liste, "Tunis", "International", NULL) == 1);
    assert(gtk_tree_model_get_iter_first(modele, &ligne));
    gtk_tree_model_get(modele, &ligne, 7, &valeur, -1);
    assert(strcmp(valeur, "Fermé") == 0);
    g_free(valeur);
    /* Modifier le code sans changer l'ID, puis relire le modele. */
    strcpy(a.code, "CDG");
    assert(!modifier_aeroport(fichier, 22, a));
    assert(chercher_code(fichier, "TUN").id == 22);
    assert(chercher_code(fichier, "CDG").id == 23);
    strcpy(a.code, "ALG");
    strcpy(a.nom, "Houari Boumédiène");
    strcpy(a.ville, "Alger");
    strcpy(a.pays, "Algérie");
    assert(modifier_aeroport(fichier, 22, a));
    assert(chercher_code(fichier, "TUN").id == -1);
    assert(chercher_code(fichier, "ALG").id == 22);
    assert(afficher_aeroport(fichier, liste) == 3);
    assert(gtk_tree_model_iter_nth_child(modele, &ligne, NULL, 1));
    const char *modifie[] = {"22", "ALG", "Houari Boumédiène", "Alger",
                             "Algérie", "20", "International", "Fermé"};
    for (int i = 0; i < 8; i++) {
        gtk_tree_model_get(modele, &ligne, i, &valeur, -1);
        assert(strcmp(valeur, modifie[i]) == 0);
        g_free(valeur);
    }
    assert(supprimer_aeroport(fichier, 22));
    assert(!supprimer_aeroport(fichier, 22));
    assert(afficher_aeroport(fichier, liste) == 2);
    assert(gtk_tree_model_iter_n_children(modele, NULL) == 2);
    assert(chercher_aeroport(fichier, 21).capacite == 123);
    assert(chercher_code(fichier, "CDG").id == 23);
    g_object_unref(liste);
    assert(chercher_code(fichier, "ALG").id == -1);
    assert(chercher_code(fichier, "TUN").id == -1);
    assert(supprimer_aeroport(fichier, 23));
    aeroport ancien = chercher_aeroport(fichier, 21);
    ancien.statut = 0;
    strcpy(ancien.type, "International");
    assert(ajouter_aeroport("simple.txt", ancien));
    assert(strcmp(chercher_code("simple.txt", "are").type, "International") == 0);
    assert(chercher_code("simple.txt", "are").statut == 0);
    ancien.statut = 1;
    strcpy(ancien.type, "National");
    assert(modifier_aeroport("simple.txt", 21, ancien));
    assert(strcmp(chercher_aeroport("simple.txt", 21).type, "National") == 0);
    assert(chercher_code("simple.txt", "are").statut == 1);
    f = fopen("invalide.txt", "w");
    assert(f != NULL);
    fputs("21 are ela tunis tunis 123\nligne incorrecte\n", f);
    fclose(f);
    assert(!supprimer_aeroport("invalide.txt", 21));
    assert(chercher_aeroport("invalide.txt", 21).id == 21);
    return 0;
}
