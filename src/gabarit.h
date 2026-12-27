/*
 * gabarit.h — pages modèles des modules 2 à 6 (fenêtres window_admin et window_espace)
 *
 * Ce code sert d'exemple de branchement : chaque membre garde la mise en forme de sa page
 * et remplace ces fonctions génériques par celles de son module (vol_admin.c, res_admin.c...).
 */
#ifndef GABARIT_H
#define GABARIT_H

#include <gtk/gtk.h>

void onglet_aeroport(int page);
void actualiser_aeroports(void);
void     gabarit_admin_ouvrir(void);
void     gabarit_admin_fermer(void);
void     gabarit_espace_ouvrir(const char *identifiant);
void     gabarit_espace_fermer(void);
gboolean gabarit_touche(GtkWidget *fenetre, GdkEventKey *e);

/* boutons et champs communs à toutes les pages modèles : le préfixe (vol, res...) est lu
   dans le nom Glade du widget qui a émis le signal */
void gabarit_nouveau(GtkWidget *w);
void gabarit_enregistrer(GtkWidget *w);
void gabarit_vider(GtkWidget *w);
void gabarit_supprimer(GtkWidget *w);
void gabarit_filtre(GtkWidget *w);
void gabarit_recherche(GtkWidget *w);
void gabarit_action(GtkWidget *w);

#endif
