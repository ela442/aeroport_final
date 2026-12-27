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

    char *id, *code, *nom, *ville, *pays, *capacite, *type;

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
