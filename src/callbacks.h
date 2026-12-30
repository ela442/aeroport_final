#ifndef CALLBACKS_H_INCLUDED
#define CALLBACKS_H_INCLUDED

#include <gtk/gtk.h>

gboolean on_ae_onglet_affectation_press(GtkWidget *widget, GdkEventButton *event, gpointer data);
gboolean on_ae_onglet_stats_press(GtkWidget *widget, GdkEventButton *event, gpointer data);
void on_ae_stats_change(GtkWidget *widget, gpointer data);
void on_ae_calculer_clicked(GtkButton *button, gpointer data);
gboolean on_ae_onglet_charge_press(GtkWidget *widget, GdkEventButton *event, gpointer data);
void on_ae_charge_change(GtkWidget *widget, gpointer data);
void on_ae_calcul_charge_clicked(GtkButton *button, gpointer data);
void on_ae_page_changed(GtkNotebook *livre, GtkNotebookPage *page, guint numero, gpointer data);
void on_ae_affecter_clicked(GtkButton *button, gpointer data);

void on_adm_page_changed(GtkNotebook *livre, GtkNotebookPage *page, guint numero, gpointer data);

gboolean on_bascule_theme_button_press_event(GtkWidget *widget, GdkEventButton *event, gpointer user_data);

gboolean on_icone_burger_button_press_event(GtkWidget *widget, GdkEventButton *event, gpointer user_data);

gboolean on_nav_button_press_event(GtkWidget *widget, GdkEventButton *event, gpointer user_data);

void on_btnf_deconnexion_clicked(GtkButton *button, gpointer user_data);

gboolean on_window_connexion_delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data);

void on_cnx_entry_login_activate(GtkEntry *entry, gpointer user_data);

void on_cnx_entry_mdp_activate(GtkEntry *entry, gpointer user_data);

void on_cnx_btnp_connecter_clicked(GtkButton *button, gpointer user_data);

void on_cnx_btnf_quitter_clicked(GtkButton *button, gpointer user_data);

void on_window_admin_destroy(GtkObject *object, gpointer user_data);

gboolean on_window_admin_key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer user_data);

void on_gabarit_recherche_changed(GtkEditable *editable, gpointer user_data);

void on_gabarit_filtre_changed(GtkComboBox *combobox, gpointer user_data);

void on_gabarit_nouveau_clicked(GtkButton *button, gpointer user_data);

void on_gabarit_enregistrer_clicked(GtkButton *button, gpointer user_data);

void on_gabarit_vider_clicked(GtkButton *button, gpointer user_data);

void on_gabarit_supprimer_clicked(GtkButton *button, gpointer user_data);

void on_gabarit_action_clicked(GtkButton *button, gpointer user_data);

void on_ae_recherche_passager(GtkWidget *widget, gpointer data);

void on_window_espace_destroy(GtkObject *object, gpointer user_data);

gboolean on_window_espace_key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer user_data);

void on_ae_btnf_modifier_clicked(GtkButton *button, gpointer data);

void on_ae_table_liste_row_activated(GtkTreeView *vue, GtkTreePath *chemin,
                                    GtkTreeViewColumn *colonne, gpointer data);

void on_ae_btnp_enregistrer_clicked(GtkButton *button, gpointer user_data);

void on_ae_btnd_supprimer_clicked(GtkButton *button, gpointer data);

void on_ae_reset_clicked(GtkButton *button, gpointer data);

#endif
