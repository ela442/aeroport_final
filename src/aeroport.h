#ifndef AEROPORT_H_INCLUDED
#define AEROPORT_H_INCLUDED

#include <stdio.h>
#include <gtk/gtk.h>

typedef struct
{
    int id;
    int capacite;
    char code[4];
    char nom[50];
    char ville[30];
    char pays[30];
    char type[14];
} aeroport;

typedef struct
{
    int id_vol;
    char depart[4];
    char arrivee[4];
    char date[11];
} vol;

int convertir_entier_aeroport(char *texte);
int entier_positif_aeroport(char *texte, int maximum);

int ajouter_aeroport(char *fichier, aeroport a);
int modifier_aeroport(char *fichier, int id, aeroport nouveau);
int supprimer_aeroport(char *fichier, int id);

aeroport chercher_aeroport(char *fichier, int id);
aeroport chercher_code(char *fichier, char *code);

int afficher_aeroport(char *fichier, GtkListStore *liste);
int rechercher_ville(char *fichier, char *ville, GtkListStore *liste);
int filtrer_aeroports(char *fichier, GtkListStore *liste,
                     char *texte, char *type, char *pays);

int verifierAffectation(char *depart, char *arrivee);
int affecter_aeroports(char *fichier, vol v);
void statistiques_aeroport(char *fichier, char *code);
int compter_vols_jour(char *fichier, char *code, char *date);
int verifier_capacite(char *fichier, char *code, char *date);

#endif
