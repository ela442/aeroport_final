/*
 * connexion.h — fenêtre de connexion (window_connexion), avion animé
 */
#ifndef CONNEXION_H
#define CONNEXION_H

#include <gtk/gtk.h>

void connexion_ouvrir(void);      /* au démarrage (main.c) */
void connexion_revenir(void);     /* après une déconnexion */
void connexion_valider(void);     /* bouton « Se connecter » ou Entrée dans le mot de passe */
void connexion_focus_mdp(void);   /* Entrée dans l'identifiant */

#endif
