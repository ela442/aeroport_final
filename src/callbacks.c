#include <errno.h>
#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <gtk/gtk.h>
#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "ui_theme.h"
#include "ui_shell.h"
#include "connexion.h"
#include "gabarit.h"
#include "aeroport.h"
#include <string.h>

void on_adm_page_changed(GtkNotebook *livre, GtkNotebookPage *page, guint numero, gpointer data)
{
    /* Chaque page commence en haut à gauche, même après un défilement. */
    GtkWidget *zone = lookup_widget(GTK_WIDGET(livre), "adm_scroll_pages");
    GtkScrolledWindow *scroll = GTK_SCROLLED_WINDOW(zone);

    gtk_adjustment_set_value(gtk_scrolled_window_get_hadjustment(scroll), 0);
    gtk_adjustment_set_value(gtk_scrolled_window_get_vadjustment(scroll), 0);
}

gboolean on_bascule_theme_button_press_event(GtkWidget *widget, GdkEventButton *event, gpointer user_data)
{
    theme_basculer();
    return TRUE;
}

gboolean on_icone_burger_button_press_event(GtkWidget *widget, GdkEventButton *event, gpointer user_data)
{
    Shell *s = shell_de(widget);

    if (s != NULL)
        shell_menu_basculer(s);

    return TRUE;
}

gboolean on_nav_button_press_event(GtkWidget *widget, GdkEventButton *event, gpointer user_data)
{
    Shell *s = shell_de(widget);
    int i = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(widget), "index"));

    if (s != NULL && i != s->actif)
        shell_selectionner(s, i, TRUE);

    return TRUE;
}

void on_btnf_deconnexion_clicked(GtkButton *button, gpointer user_data)
{
    gtk_widget_destroy(gtk_widget_get_toplevel(GTK_WIDGET(button)));
}

gboolean on_window_connexion_delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data)
{
    gtk_main_quit();
    return FALSE;
}

void on_cnx_entry_login_activate(GtkEntry *entry, gpointer user_data)
{
    connexion_focus_mdp();
}

void on_cnx_entry_mdp_activate(GtkEntry *entry, gpointer user_data)
{
    connexion_valider();
}

void on_cnx_btnp_connecter_clicked(GtkButton *button, gpointer user_data)
{
    connexion_valider();
}

void on_cnx_btnf_quitter_clicked(GtkButton *button, gpointer user_data)
{
    gtk_main_quit();
}

void on_window_admin_destroy(GtkObject *object, gpointer user_data)
{
    gabarit_admin_fermer();
}

gboolean on_window_admin_key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer user_data)
{
    return gabarit_touche(widget, event);
}

void on_gabarit_recherche_changed(GtkEditable *editable, gpointer user_data)
{
    gabarit_recherche(GTK_WIDGET(editable));
}

void on_gabarit_filtre_changed(GtkComboBox *combobox, gpointer user_data)
{
    gabarit_filtre(GTK_WIDGET(combobox));
}

void on_gabarit_nouveau_clicked(GtkButton *button, gpointer user_data)
{
    gabarit_nouveau(GTK_WIDGET(button));
}

void on_gabarit_enregistrer_clicked(GtkButton *button, gpointer user_data)
{
    gabarit_enregistrer(GTK_WIDGET(button));
}

void on_gabarit_vider_clicked(GtkButton *button, gpointer user_data)
{
    gabarit_vider(GTK_WIDGET(button));
}

void on_gabarit_supprimer_clicked(GtkButton *button, gpointer user_data)
{
    gabarit_supprimer(GTK_WIDGET(button));
}

void on_gabarit_action_clicked(GtkButton *button, gpointer user_data)
{
    gabarit_action(GTK_WIDGET(button));
}

void on_ae_recherche_passager(GtkWidget *widget, gpointer data)
{
    GtkWidget *champ = lookup_widget(widget, "ae_entry_erecherche");
    GtkWidget *message = lookup_widget(widget, "ae_t2_eresultat");
    GtkWidget *table = lookup_widget(widget, "ae_table_eliste");
    GtkTreeModel *modele = gtk_tree_view_get_model(GTK_TREE_VIEW(table));
    GtkListStore *liste = GTK_LIST_STORE(modele);
    char *mot = g_strdup(gtk_entry_get_text(GTK_ENTRY(champ)));
    char texte[80];
    int nombre;

    g_strstrip(mot);
    /* La recherche par identifiant est réservée à la page admin. */
    if (mot[0] != '\0' && strspn(mot, "0123456789") == strlen(mot))
    {
        gtk_list_store_clear(liste);
        gtk_label_set_text(GTK_LABEL(message), "Saisissez une ville ou un code IATA.");
        g_free(mot);
        return;
    }

    nombre = filtrer_aeroports("aeroports.txt", liste, mot, NULL, NULL);
    g_free(mot);

    if (nombre < 0)
        strcpy(texte, "Impossible de lire les aéroports.");
    else if (nombre == 0)
        strcpy(texte, "Aucun aéroport trouvé.");
    else if (nombre == 1)
        strcpy(texte, "1 aéroport trouvé");
    else
        sprintf(texte, "%d aéroports trouvés", nombre);

    gtk_label_set_text(GTK_LABEL(message), texte);
}

void on_window_espace_destroy(GtkObject *object, gpointer user_data)
{
    gabarit_espace_fermer();
}

gboolean on_window_espace_key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer user_data)
{
    return gabarit_touche(widget, event);
}

gboolean lire_texte_ae(GtkWidget *widget, char *nom, char *dest, int taille)
{
    GtkWidget *champ = lookup_widget(widget, nom);
    char *texte = g_strdup(gtk_entry_get_text(GTK_ENTRY(champ)));
    int i;

    if (taille <= 0 || strlen(texte) >= (unsigned int)taille)
    {
        g_free(texte);
        return FALSE;
    }

    for (i = 0; texte[i] != '\0'; i++)
    {
        if (texte[i] == '\t' || texte[i] == '\r' || texte[i] == '\n')
        {
            g_free(texte);
            return FALSE;
        }
    }

    strcpy(dest, texte);
    g_free(texte);
    g_strstrip(dest);

    if (dest[0] == '\0')
        return FALSE;

    return TRUE;
}

void ouvrir_fiche_ae(GtkTreeView *vue)
{
    GtkWidget *widget = GTK_WIDGET(vue);
    GtkTreeSelection *selection = gtk_tree_view_get_selection(vue);
    GtkTreeModel *modele;
    GtkTreeIter ligne;

    GtkWidget *champ_id = lookup_widget(widget, "ae_entry_id");
    GtkWidget *vols = lookup_widget(widget, "ae_spin_vols");
    GtkWidget *titre = lookup_widget(widget, "ae_stitre_fiche");
    GtkWidget *radio;
    GtkWidget *champ;

    char *id, *code, *nom, *ville, *pays, *capacite, *type, *statut;

    if (gtk_tree_selection_get_selected(selection, &modele, &ligne) == 0)
    {
        anim_toast(&shell_de(widget)->toast, FALSE,
                   "Sélectionnez un aéroport à modifier");
        return;
    }

    gtk_tree_model_get(modele, &ligne,
                       0, &id,
                       1, &code,
                       2, &nom,
                       3, &ville,
                       4, &pays,
                       5, &capacite,
                       6, &type,
                       7, &statut,
                       -1);

    gtk_entry_set_text(GTK_ENTRY(champ_id), id);

    g_object_set_data_full(G_OBJECT(champ_id), "id-original", id, g_free);

    gtk_editable_set_editable(GTK_EDITABLE(champ_id), FALSE);

    champ = lookup_widget(widget, "ae_entry_iata");
    gtk_entry_set_text(GTK_ENTRY(champ), code);

    champ = lookup_widget(widget, "ae_entry_nom");
    gtk_entry_set_text(GTK_ENTRY(champ), nom);

    champ = lookup_widget(widget, "ae_entry_ville");
    gtk_entry_set_text(GTK_ENTRY(champ), ville);

    champ = lookup_widget(widget, "ae_entry_pays");
    gtk_entry_set_text(GTK_ENTRY(champ), pays);

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(vols),
                              g_ascii_strtod(capacite, NULL));

    gtk_entry_set_text(GTK_ENTRY(vols), capacite);

    if (strcmp(type, "International") == 0)
        radio = lookup_widget(widget, "ae_radio_international");
    else
        radio = lookup_widget(widget, "ae_radio_national");

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio), TRUE);

    g_free(code);
    g_free(nom);
    g_free(ville);
    g_free(pays);
    g_free(capacite);
    g_free(type);

    champ = lookup_widget(widget, "ae_check_ouvert");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(champ), strcmp(statut, "Ouvert") == 0);
    g_free(statut);

    gtk_label_set_text(GTK_LABEL(titre), "Modifier un aéroport");

    onglet_aeroport(1);
}

void on_ae_btnf_modifier_clicked(GtkButton *button, gpointer data)
{
    GtkWidget *vue = lookup_widget(GTK_WIDGET(button), "ae_table_liste");

    (void) data;

    ouvrir_fiche_ae(GTK_TREE_VIEW(vue));
}

void on_ae_table_liste_row_activated(GtkTreeView *vue, GtkTreePath *chemin,
                                     GtkTreeViewColumn *colonne, gpointer data)
{
    GtkTreeSelection *selection = gtk_tree_view_get_selection(vue);

    (void) colonne;
    (void) data;

    gtk_tree_selection_select_path(selection, chemin);

    ouvrir_fiche_ae(vue);
}

int entier_valide_ae(char *texte, int maximum)
{
    return entier_positif_aeroport(texte, maximum);
}

void on_ae_btnp_enregistrer_clicked(GtkButton *button, gpointer user_data)
{
    GtkWidget *widget = GTK_WIDGET(button);
    Shell *fenetre = shell_de(widget);

    aeroport a = {0};

    GtkWidget *champ_id = lookup_widget(widget, "ae_entry_id");
    GtkWidget *vols = lookup_widget(widget, "ae_spin_vols");
    GtkWidget *ouvert = lookup_widget(widget, "ae_check_ouvert");
    GtkWidget *national = lookup_widget(widget, "ae_radio_national");
    GtkWidget *international = lookup_widget(widget, "ae_radio_international");

    char *original;
    char *id;
    char *capacite;

    int i;
    int valide;

    (void) user_data;

    original = g_object_get_data(G_OBJECT(champ_id), "id-original");

    if (original != NULL)
        id = g_strdup(original);
    else
        id = g_strdup(gtk_entry_get_text(GTK_ENTRY(champ_id)));

    if (entier_valide_ae(id, G_MAXINT) == 0)
    {
        g_free(id);

        anim_toast(&fenetre->toast, FALSE,
                   "Identifiant entier invalide");
        return;
    }

    a.id = convertir_entier_aeroport(id);

    g_free(id);

    valide = lire_texte_ae(widget, "ae_entry_iata", a.code, sizeof a.code);

    if (strlen(a.code) != 3)
        valide = FALSE;

    if (valide == TRUE)
    {
        for (i = 0; i < 3; i++)
        {
            if (g_ascii_isalpha(a.code[i]) == 0)
                valide = FALSE;
        }
    }

    if (valide == FALSE)
    {
        anim_toast(&fenetre->toast, FALSE,
                   "Code IATA : trois lettres requises");
        return;
    }

    valide = lire_texte_ae(widget, "ae_entry_nom", a.nom, sizeof a.nom);

    if (valide == TRUE)
        valide = lire_texte_ae(widget, "ae_entry_ville", a.ville, sizeof a.ville);

    if (valide == TRUE)
        valide = lire_texte_ae(widget, "ae_entry_pays", a.pays, sizeof a.pays);

    if (valide == FALSE)
    {
        anim_toast(&fenetre->toast, FALSE,
                   "Nom, ville ou pays vide, trop long ou invalide");
        return;
    }

    capacite = g_strdup(gtk_entry_get_text(GTK_ENTRY(vols)));

    if (entier_valide_ae(capacite, 2000) == 0)
    {
        g_free(capacite);

        anim_toast(&fenetre->toast, FALSE,
                   "Capacité attendue entre 0 et 2000");
        return;
    }

    g_free(capacite);

    gtk_spin_button_update(GTK_SPIN_BUTTON(vols));

    a.statut = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(ouvert));
    a.capacite = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(vols));

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(national)))
        strcpy(a.type, "National");

    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(international)))
        strcpy(a.type, "International");

    else
    {
        anim_toast(&fenetre->toast, FALSE,
                   "Choisissez un type d’aéroport");
        return;
    }

    if (original != NULL)
    {
        if (modifier_aeroport("aeroports.txt", a.id, a) == 0)
        {
            anim_toast(&fenetre->toast, FALSE,
                       "Modification impossible : code déjà utilisé, ID absent ou erreur de fichier");
            return;
        }

        actualiser_aeroports();
        gabarit_vider(widget);
        onglet_aeroport(0);

        anim_toast(&fenetre->toast, TRUE, "Aéroport modifié");
    }
    else
    {
        if (ajouter_aeroport("aeroports.txt", a) == 0)
        {
            anim_toast(&fenetre->toast, FALSE,
                       "Échec : ID ou code déjà utilisé, ou erreur de fichier");
            return;
        }

        actualiser_aeroports();

        anim_toast(&fenetre->toast, TRUE, "Aéroport ajouté");
    }
}

void on_ae_btnd_supprimer_clicked(GtkButton *button, gpointer data)
{
    GtkWidget *widget = GTK_WIDGET(button);
    Shell *fenetre = shell_de(widget);

    GtkTreeView *vue = GTK_TREE_VIEW(lookup_widget(widget, "ae_table_liste"));
    GtkTreeSelection *selection = gtk_tree_view_get_selection(vue);
    GtkTreeModel *modele;
    GtkTreeIter ligne;

    GtkWidget *champ_id = lookup_widget(widget, "ae_entry_id");
    GtkWidget *dialogue;
    GtkWidget *oui;
    GtkWidget *non;

    char *original;
    char *texte_id;
    char *code;

    int id;
    int reponse;

    (void) data;

    if (gtk_tree_selection_get_selected(selection, &modele, &ligne) == 0)
    {
        anim_toast(&fenetre->toast, FALSE,
                   "Sélectionnez un aéroport à supprimer");
        return;
    }

    gtk_tree_model_get(modele, &ligne, 0, &texte_id, 1, &code, -1);

    original = g_object_get_data(G_OBJECT(champ_id), "id-original");

    if (original != NULL && strcmp(original, texte_id) != 0)
    {
        g_free(texte_id);
        g_free(code);

        anim_toast(&fenetre->toast, FALSE,
                   "La sélection a changé. Rouvrez la fiche à supprimer.");
        return;
    }

    id = convertir_entier_aeroport(texte_id);

    g_free(texte_id);

    dialogue = gtk_message_dialog_new(
        GTK_WINDOW(gtk_widget_get_toplevel(widget)),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_NONE,
        "Supprimer l’aéroport %s (ID %d) ?", code, id);

    g_free(code);

    gtk_window_set_title(GTK_WINDOW(dialogue), "Confirmation");

    gtk_container_set_border_width(GTK_CONTAINER(dialogue), 12);

    gtk_message_dialog_format_secondary_text(
        GTK_MESSAGE_DIALOG(dialogue),
        "Cette action est définitive.");

    non = gtk_dialog_add_button(GTK_DIALOG(dialogue), "Non", GTK_RESPONSE_NO);

    ui_bouton_style(non, "ca-btn-fantome");

    oui = gtk_dialog_add_button(GTK_DIALOG(dialogue), "Oui", GTK_RESPONSE_YES);

    ui_bouton_style(oui, "ca-btn-danger");

    gtk_dialog_set_default_response(GTK_DIALOG(dialogue), GTK_RESPONSE_NO);

    reponse = gtk_dialog_run(GTK_DIALOG(dialogue));

    gtk_widget_destroy(dialogue);

    if (reponse != GTK_RESPONSE_YES)
        return;

    if (supprimer_aeroport("aeroports.txt", id) == 0)
    {
        anim_toast(&fenetre->toast, FALSE,
                   "Suppression impossible : aéroport absent ou erreur de fichier");
        return;
    }

    actualiser_aeroports();
    gabarit_vider(widget);
    onglet_aeroport(0);

    anim_toast(&fenetre->toast, TRUE, "Aéroport supprimé");
}

void on_ae_reset_clicked(GtkButton *button, gpointer data)
{
    (void) button;
    (void) data;

    actualiser_aeroports();
}

/* Les deux listes contiennent les mêmes codes, avec des choix indépendants. */
int remplir_combos_ae(GtkWidget *widget)
{
    GtkComboBox *depart = GTK_COMBO_BOX(lookup_widget(widget, "ae_combo_depart"));
    GtkComboBox *arrivee = GTK_COMBO_BOX(lookup_widget(widget, "ae_combo_arrivee"));
    aeroport a;
    FILE *f;
    int lecture, nombre = 0;

    gtk_list_store_clear(GTK_LIST_STORE(gtk_combo_box_get_model(depart)));
    gtk_list_store_clear(GTK_LIST_STORE(gtk_combo_box_get_model(arrivee)));
    f = fopen("aeroports.txt", "r");
    if (f == NULL)
        return errno == ENOENT ? 0 : -1;

    while ((lecture = lire_aeroport(f, &a, NULL)) == 1)
    {
        if (a.statut == 1)
        {
            gtk_combo_box_append_text(depart, a.code);
            gtk_combo_box_append_text(arrivee, a.code);
            nombre++;
        }
    }
    fclose(f);
    return lecture < 0 ? -1 : nombre;
}

int afficher_affectations_ae(GtkWidget *widget)
{
    GtkTreeView *vue = GTK_TREE_VIEW(lookup_widget(widget, "ae_table_affectations"));
    GtkListStore *liste = GTK_LIST_STORE(gtk_tree_view_get_model(vue));
    GtkTreeIter ligne;
    affectation_ae v;
    char id[16];
    int lecture;
    FILE *f;

    gtk_list_store_clear(liste);
    f = fopen(FICHIER_AFFECTATIONS_AE, "r");
    if (f == NULL)
        return errno == ENOENT;

    while ((lecture = lire_affectation(f, &v)) == 1)
    {
        sprintf(id, "%d", v.id_vol);
        gtk_list_store_append(liste, &ligne);
        gtk_list_store_set(liste, &ligne, 0, id, 1, v.depart,
                           2, v.arrivee, 3, v.date, -1);
    }
    fclose(f);
    return lecture == 0;
}

gboolean on_ae_onglet_affectation_press(GtkWidget *widget, GdkEventButton *event, gpointer data)
{
    onglet_aeroport(2);
    /* Le clic est traité : le gestionnaire générique ne le rejoue pas. */
    return TRUE;
}

gboolean on_ae_onglet_stats_press(GtkWidget *widget, GdkEventButton *event, gpointer data)
{
    onglet_aeroport(3);
    return TRUE;
}

/* Effacer les anciens chiffres si la période ou l'aéroport change. */
void on_ae_stats_change(GtkWidget *widget, gpointer data)
{
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_departs")), "—");
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_arrivees")), "—");
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_total")), "—");
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_t2_stats")),
                       "Sélectionnez un aéroport et une période.");
}

void charger_aeroports_ae(GtkWidget *widget, char *liste, char *info, char *bouton)
{
    GtkComboBox *combo = GTK_COMBO_BOX(lookup_widget(widget, liste));
    GtkLabel *message = GTK_LABEL(lookup_widget(widget, info));
    FILE *f = fopen("aeroports.txt", "r");
    aeroport a;
    int lecture = 0, nombre = 0;

    if (f == NULL && errno != ENOENT)
        lecture = -1;
    gtk_list_store_clear(GTK_LIST_STORE(gtk_combo_box_get_model(combo)));
    if (f != NULL)
    {
        /* Les aéroports fermés peuvent aussi avoir des vols passés. */
        while ((lecture = lire_aeroport(f, &a, NULL)) == 1)
        {
            gtk_combo_box_append_text(combo, a.code);
            nombre++;
        }
        fclose(f);
    }

    gtk_widget_set_sensitive(lookup_widget(widget, bouton), nombre > 0 && lecture == 0);
    if (lecture < 0)
        gtk_label_set_text(message, "Erreur de lecture des aéroports.");
    else if (nombre == 0)
        gtk_label_set_text(message, "Aucun aéroport enregistré.");
    else
        gtk_combo_box_set_active(combo, 0);
}

gboolean on_ae_onglet_charge_press(GtkWidget *widget, GdkEventButton *event, gpointer data)
{
    onglet_aeroport(4);
    return TRUE;
}

void on_ae_charge_change(GtkWidget *widget, gpointer data)
{
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_maximum")), "—");
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_nbvols")), "—");
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_reste")), "—");
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_t2_charge")),
                       "Sélectionnez un aéroport et une date.");
}

void on_ae_calcul_charge_clicked(GtkButton *button, gpointer data)
{
    GtkWidget *widget = GTK_WIDGET(button);
    GtkComboBox *combo = GTK_COMBO_BOX(lookup_widget(widget, "ae_combo_charge"));
    GtkCalendar *cal = GTK_CALENDAR(lookup_widget(widget, "ae_calendar_charge"));
    GtkLabel *message = GTK_LABEL(lookup_widget(widget, "ae_t2_charge"));
    guint jour, mois, annee;
    char date[11], texte[64];
    char *code;
    aeroport a;
    int vols, reste;

    on_ae_charge_change(widget, NULL);
    gtk_calendar_get_date(cal, &annee, &mois, &jour);
    if (jour == 0 || annee == 0 || annee > 9999)
        return;
    /* Les mois de GTK commencent à zéro. */
    snprintf(date, sizeof date, "%02u/%02u/%04u", jour, mois + 1, annee);
    code = gtk_combo_box_get_active_text(combo);
    if (code == NULL)
        return;
    a = chercher_code("aeroports.txt", code);
    g_free(code);
    if (a.id == -1)
    {
        gtk_label_set_text(message, "Aéroport introuvable.");
        return;
    }

    vols = compter_vols_jour(FICHIER_AFFECTATIONS_AE, a.code, date);
    if (vols < 0)
    {
        gtk_label_set_text(message, "Erreur de lecture des affectations.");
        return;
    }
    reste = a.capacite - vols;
    if (reste < 0)
        reste = 0;

    sprintf(texte, "%d", a.capacite);
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_maximum")), texte);
    sprintf(texte, "%d", vols);
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_nbvols")), texte);
    sprintf(texte, "%d", reste);
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_reste")), texte);

    if (!verifier_capacite(FICHIER_AFFECTATIONS_AE, a.code, date))
    {
        if (vols > a.capacite)
            sprintf(texte, "Alerte : capacité dépassée de %d vol(s).", vols - a.capacite);
        else
            strcpy(texte, "Alerte : capacité maximale atteinte.");
        gtk_label_set_text(message, texte);
        anim_toast(&shell_de(widget)->toast, FALSE, texte);
    }
    else if (!a.statut)
        gtk_label_set_text(message, "Aéroport fermé. Aucune nouvelle affectation possible.");
    else
        gtk_label_set_text(message, "Capacité disponible pour cette journée.");
}

int date_calendrier_ae(GtkWidget *widget, char *nom)
{
    guint annee, mois, jour;
    GtkCalendar *calendrier = GTK_CALENDAR(lookup_widget(widget, nom));
    gtk_calendar_get_date(calendrier, &annee, &mois, &jour);
    if (jour == 0 || annee == 0 || annee > 9999)
        return 0;
    /* GTK numérote les mois de 0 à 11. */
    return annee * 10000 + (mois + 1) * 100 + jour;
}

void on_ae_calculer_clicked(GtkButton *button, gpointer data)
{
    GtkWidget *widget = GTK_WIDGET(button);
    GtkComboBox *combo = GTK_COMBO_BOX(lookup_widget(widget, "ae_combo_stats"));
    GtkLabel *message = GTK_LABEL(lookup_widget(widget, "ae_t2_stats"));
    int debut = date_calendrier_ae(widget, "ae_calendar_debut");
    int fin = date_calendrier_ae(widget, "ae_calendar_fin");
    int departs, arrivees, ok;
    char texte[32];
    char *code;

    on_ae_stats_change(widget, NULL);
    if (debut == 0 || fin == 0 || debut > fin)
    {
        gtk_label_set_text(message, "Sélectionnez deux dates valides, du début à la fin.");
        return;
    }
    code = gtk_combo_box_get_active_text(combo);
    if (code == NULL)
        return;

    ok = statistiques_periode_ae(FICHIER_AFFECTATIONS_AE, code, debut, fin, &departs, &arrivees);
    g_free(code);
    if (!ok)
    {
        gtk_label_set_text(message, "Erreur de lecture des affectations.");
        return;
    }
    sprintf(texte, "%d", departs);
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_departs")), texte);
    sprintf(texte, "%d", arrivees);
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_arrivees")), texte);
    sprintf(texte, "%d", departs + arrivees);
    gtk_label_set_text(GTK_LABEL(lookup_widget(widget, "ae_stitre_total")), texte);
    gtk_label_set_text(message, departs + arrivees == 0 ?
                       "Aucun vol sur cette période." : "Résultats de la période, dates incluses.");
}

void on_ae_page_changed(GtkNotebook *livre, GtkNotebookPage *page, guint numero, gpointer data)
{
    GtkWidget *widget = GTK_WIDGET(livre);
    GtkWidget *bouton, *message;
    int nombre, lisible;

    on_adm_page_changed(livre, page, numero, data);
    if (numero == 3)
    {
        on_ae_stats_change(widget, NULL);
        charger_aeroports_ae(widget, "ae_combo_stats", "ae_t2_stats", "ae_btnp_calculer");
    }
    if (numero == 4)
    {
        on_ae_charge_change(widget, NULL);
        charger_aeroports_ae(widget, "ae_combo_charge", "ae_t2_charge", "ae_btnp_calcul_charge");
    }
    if (numero != 2)
        return;

    bouton = lookup_widget(widget, "ae_btnp_affecter");
    message = lookup_widget(widget, "ae_t2_affectation");
    nombre = remplir_combos_ae(widget);
    lisible = afficher_affectations_ae(widget);
    gtk_widget_set_sensitive(bouton, nombre >= 2 && lisible);
    if (!lisible)
        gtk_label_set_text(GTK_LABEL(message), "Erreur de lecture des affectations.");
    else if (nombre < 0)
        gtk_label_set_text(GTK_LABEL(message), "Erreur de lecture des aéroports.");
    else if (nombre < 2)
        gtk_label_set_text(GTK_LABEL(message), "Deux aéroports ouverts sont nécessaires.");
    else
        gtk_label_set_text(GTK_LABEL(message), "Choisissez deux aéroports ouverts.");
}

void on_ae_affecter_clicked(GtkButton *button, gpointer data)
{
    GtkWidget *widget = GTK_WIDGET(button);
    GtkLabel *message = GTK_LABEL(lookup_widget(widget, "ae_t2_affectation"));
    GtkComboBox *depart = GTK_COMBO_BOX(lookup_widget(widget, "ae_combo_depart"));
    GtkComboBox *arrivee = GTK_COMBO_BOX(lookup_widget(widget, "ae_combo_arrivee"));
    affectation_ae v = {0};
    char id[12];
    char *code, *erreur;

    if (!lire_texte_ae(widget, "ae_entry_id_vol", id, sizeof id) ||
        !entier_positif_aeroport(id, G_MAXINT) || convertir_entier_aeroport(id) == 0)
    {
        gtk_label_set_text(message, "Saisissez un identifiant de vol positif.");
        return;
    }
    v.id_vol = convertir_entier_aeroport(id);
    if (!lire_texte_ae(widget, "ae_entry_date_vol", v.date, sizeof v.date))
    {
        gtk_label_set_text(message, "Saisissez une date au format JJ/MM/AAAA.");
        return;
    }
    if (gtk_combo_box_get_active(depart) < 0 || gtk_combo_box_get_active(arrivee) < 0)
    {
        gtk_label_set_text(message, "Sélectionnez le départ et l’arrivée.");
        return;
    }

    code = gtk_combo_box_get_active_text(depart);
    strcpy(v.depart, code);
    g_free(code);
    code = gtk_combo_box_get_active_text(arrivee);
    strcpy(v.arrivee, code);
    g_free(code);

    if (!affecter_aeroports(FICHIER_AFFECTATIONS_AE, v))
    {
        erreur = erreur_affectation(FICHIER_AFFECTATIONS_AE, v);
        gtk_label_set_text(message, erreur ? erreur : "Échec de l’enregistrement.");
        return;
    }

    if (afficher_affectations_ae(widget))
        gtk_label_set_text(message, "Affectation enregistrée.");
    else
        gtk_label_set_text(message, "Affectation enregistrée, erreur de relecture.");
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(widget, "ae_entry_id_vol")), "");
    gtk_combo_box_set_active(depart, -1);
    gtk_combo_box_set_active(arrivee, -1);
}
