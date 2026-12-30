/*
 * gabarit.c — pages modèles des modules 2 à 6
 *
 * Ce que chaque page montre, et que chaque module doit retrouver chez lui :
 *   - les onglets segmentés animés (ui_onglets_attacher, dans ui_shell.c) ;
 *   - une combo box STATIQUE dans la fiche (liste écrite dans Glade : P_combo_statut, P_combo_classe...) ;
 *   - une combo box DYNAMIQUE en filtre de la liste (P_combo_f_..., vide dans Glade, remplie ici) ;
 *   - une liste GtkTreeView avec ses colonnes ; une fiche en deux cartes ; des boutons qui lisent les champs.
 * Le module Aéroports lit aeroports.txt.
 */
#include <string.h>
#include <gdk/gdkkeysyms.h>
#include "gabarit.h"
#include "interface.h"
#include "aeroport.h"
#include "support.h"
#include "ui_theme.h"
#include "ui_anim.h"
#include "ui_shell.h"
#include "connexion.h"

typedef struct {
    const char *p;                     /* préfixe des widgets du module           */
    const char *colonnes[8];           /* en-têtes de la liste (admin)            */
    const char *filtre_tous;           /* 1re ligne de la combo dynamique         */
    const char *filtre_combo;          /* nom Glade de la combo dynamique         */
    const char *exemples[6];           /* valeurs d'exemple de la combo dynamique */
    const char *colonnes_espace[4];    /* liste de la page « espace » (NULL : pas de page) */
} Module;

static const Module MODULES[] = {
    {"vol", {"N° VOL", "DÉPART", "DESTINATION", "DATE", "STATUT", NULL}, "Toutes les destinations", "vol_combo_f_dest",
     {"Paris", "Rome", "Istanbul", "Montréal", NULL}, {"VOL", "TRAJET", "DATE", "DÈS"}},
    {"res", {"N°", "PASSAGER", "VOL", "CLASSE", "PRIX", "STATUT"}, "Tous les vols", "res_combo_f_vol",
     {"TU712", "TU214", "TU508", NULL}, {"N°", "VOL", "DATE", "STATUT"}},
    {"pn", {"MATRICULE", "NOM", "PRÉNOM", "FONCTION", "BASE", NULL}, "Toutes les bases", "pn_combo_f_base",
     {"Tunis-Carthage", "Monastir", "Djerba", NULL}, {"VOL", "DATE", "HORAIRE", "POSTE"}},
    {"av", {"IMMATRICULATION", "CONSTRUCTEUR", "MODÈLE", "CAPACITÉ", "ÉTAT", NULL}, "Tous les aéroports", "av_combo_f_aero",
     {"Tunis-Carthage", "Enfidha", "Sfax", NULL}, {NULL}},
    {"ae", {"ID", "CODE", "NOM", "VILLE", "PAYS", "CAPACITÉ", "TYPE", "STATUT"}, "Tous les pays", "ae_combo_f_pays",
     {NULL}, {NULL}},
};
#define NB_MODULES ((int) G_N_ELEMENTS(MODULES))

static GtkWidget *fen_admin = NULL, *fen_espace = NULL;
static Shell *shell_admin = NULL, *shell_espace = NULL;
static UiOnglets *onglets[NB_MODULES];

/* ---------- outils ---------- */

static GtkWidget *fenetre_de(GtkWidget *w) { return gtk_widget_get_toplevel(w); }

/* ui_habiller() donne à chaque widget le nom de son style GTK (ex. "ca-btn-primaire") :
   le nom écrit dans Glade est gardé à part, dans la donnée "nom-glade" */
static const char *nom_glade(GtkWidget *w)
{
    const char *n = g_object_get_data(G_OBJECT(w), "nom-glade");
    if (n != NULL)
        return n;
    return gtk_widget_get_name(w);
}

static void prefixe_de(GtkWidget *w, char *p, size_t taille)      /* "vol_btnp_enregistrer" -> "vol" */
{
    const char *nom = nom_glade(w);
    size_t n = strcspn(nom, "_");
    g_strlcpy(p, nom, MIN(n + 1, taille));
}

static GtkWidget *Wp(GtkWidget *fen, const char *p, const char *suite)   /* lookup_widget(fen, "p_suite") */
{
    char nom[96];
    g_snprintf(nom, sizeof nom, "%s_%s", p, suite);
    return ui_w(fen, nom);
}

static int indice_module(const char *p)
{
    int i;
    for (i = 0; i < NB_MODULES; i++)
        if (strcmp(MODULES[i].p, p) == 0) return i;
    return -1;
}

static void toast(GtkWidget *w, gboolean ok, const char *txt)
{
    Shell *s = shell_de(w);
    if (s) anim_toast(&s->toast, ok, txt);
}

static void liste_vide(GtkTreeView *tv, const char *const titres[], int n)
{
    GType types[8];
    GtkListStore *st;
    int i;
    for (i = 0; i < n; i++) {
        types[i] = G_TYPE_STRING;
        ui_colonne(tv, titres[i], i, -1, 0, i == 0);
    }
    st = gtk_list_store_newv(n, types);                  /* VOTRE BACK : une ligne par enregistrement */
    gtk_tree_view_set_model(tv, GTK_TREE_MODEL(st));
    g_object_unref(st);
}

/* combo box DYNAMIQUE : vide dans Glade, remplie à l'ouverture de la fenêtre */
static void filtre_remplir(GtkWidget *fen, const Module *m)
{
    GtkComboBox *c = GTK_COMBO_BOX(ui_w(fen, m->filtre_combo));
    int i;
    gtk_list_store_clear(GTK_LIST_STORE(gtk_combo_box_get_model(c)));
    gtk_combo_box_append_text(c, m->filtre_tous);
    for (i = 0; m->exemples[i] != NULL; i++)             /* VOTRE BACK : les valeurs lues dans le fichier */
        gtk_combo_box_append_text(c, m->exemples[i]);
    gtk_combo_box_set_active(c, 0);
}

/* parcourt la fiche et affiche dans le terminal ce que chaque champ contient */
static void lire_champs(GtkWidget *w, gpointer data)
{
    GString *s = data;
    const char *nom = nom_glade(w);
    if (GTK_IS_SPIN_BUTTON(w))
        g_string_append_printf(s, "%s=%d ", nom, gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(w)));
    else if (GTK_IS_ENTRY(w))
        g_string_append_printf(s, "%s=\"%s\" ", nom, gtk_entry_get_text(GTK_ENTRY(w)));
    else if (GTK_IS_COMBO_BOX(w)) {
        gchar *t = gtk_combo_box_get_active_text(GTK_COMBO_BOX(w));
        if (t != NULL)
            g_string_append_printf(s, "%s=%s ", nom, t);
        else
            g_string_append_printf(s, "%s=%s ", nom, "-");
        g_free(t);
    } else if (GTK_IS_TOGGLE_BUTTON(w))
        g_string_append_printf(s, "%s=%d ", nom, gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(w)));
    else if (GTK_IS_CONTAINER(w))
        gtk_container_forall(GTK_CONTAINER(w), lire_champs, s);
}

static void vider_champs(GtkWidget *w, gpointer data)
{
    if (GTK_IS_SPIN_BUTTON(w)) return;
    if (GTK_IS_ENTRY(w)) gtk_entry_set_text(GTK_ENTRY(w), "");
    else if (GTK_IS_COMBO_BOX(w)) gtk_combo_box_set_active(GTK_COMBO_BOX(w), 0);
    else if (GTK_IS_TOGGLE_BUTTON(w) && !GTK_IS_RADIO_BUTTON(w)) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(w), FALSE);
    else if (GTK_IS_CONTAINER(w)) gtk_container_forall(GTK_CONTAINER(w), vider_champs, NULL);
}

/* ---------- actions des pages modèles ---------- */

void onglet_aeroport(int page)
{
    ui_onglets_choisir(onglets[indice_module("ae")], page);
}

void gabarit_nouveau(GtkWidget *w)
{
    char p[16];
    int i;
    prefixe_de(w, p, sizeof p);
    i = indice_module(p);
    gabarit_vider(w);
    if (i >= 0) ui_onglets_choisir(onglets[i], 1);
}

void gabarit_vider(GtkWidget *w)
{
    char p[16];
    prefixe_de(w, p, sizeof p);
    gtk_container_forall(GTK_CONTAINER(Wp(fenetre_de(w), p, "hbox_cartes")), vider_champs, NULL);
    if (strcmp(p, "ae") == 0) {
        GtkWidget *id = ui_w(fen_admin, "ae_entry_id");
        GtkTreeView *vue = GTK_TREE_VIEW(ui_w(fen_admin, "ae_table_liste"));
        gtk_tree_selection_unselect_all(gtk_tree_view_get_selection(vue));
        g_object_set_data(G_OBJECT(id), "id-original", NULL);
        gtk_editable_set_editable(GTK_EDITABLE(id), TRUE);
        gtk_label_set_text(GTK_LABEL(ui_w(fen_admin, "ae_stitre_fiche")), "Nouvel enregistrement");
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ui_w(fen_admin, "ae_check_ouvert")), TRUE);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(ui_w(fen_admin, "ae_spin_vols")), 40);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ui_w(fen_admin, "ae_radio_national")), TRUE);
    }
}

void gabarit_enregistrer(GtkWidget *w)
{
    char p[16];
    GString *s = g_string_new("");
    prefixe_de(w, p, sizeof p);
    gtk_container_forall(GTK_CONTAINER(Wp(fenetre_de(w), p, "hbox_cartes")), lire_champs, s);
    g_print("[gabarit %s] fiche lue : %s\n", p, s->str);                 /* VOTRE BACK : ajouter / modifier */
    g_string_free(s, TRUE);
    toast(w, TRUE, "Fiche lue (voir le terminal) · l'enregistrement viendra de votre back");
}

void gabarit_supprimer(GtkWidget *w)
{
    GtkWidget *dlg;
    int r;
    dlg = gtk_message_dialog_new(GTK_WINDOW(fenetre_de(w)), GTK_DIALOG_MODAL, GTK_MESSAGE_OTHER, GTK_BUTTONS_NONE,
                                 "Supprimer cet enregistrement ?");
    gtk_message_dialog_format_secondary_text(GTK_MESSAGE_DIALOG(dlg), "Cette action est définitive.");
    gtk_window_set_title(GTK_WINDOW(dlg), "Confirmation");
    gtk_container_set_border_width(GTK_CONTAINER(dlg), 12);
    ui_bouton_style(gtk_dialog_add_button(GTK_DIALOG(dlg), "Annuler", GTK_RESPONSE_NO), "ca-btn-fantome");
    ui_bouton_style(gtk_dialog_add_button(GTK_DIALOG(dlg), "Supprimer", GTK_RESPONSE_YES), "ca-btn-danger");
    gtk_dialog_set_default_response(GTK_DIALOG(dlg), GTK_RESPONSE_NO);
    r = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
    if (r == GTK_RESPONSE_YES) toast(w, TRUE, "Suppression confirmée · elle viendra de votre back");
}

/* Les changements de sélection pendant le remplissage ne lancent pas de recherche. */
static gboolean chargement_ae = FALSE;

static void compteur_ae(int n)
{
    char texte[64];
    if (n < 0) strcpy(texte, "Erreur de lecture de aeroports.txt");
    else if (n == 0) strcpy(texte, "Aucun aéroport trouvé");
    else if (n == 1) strcpy(texte, "1 aéroport");
    else snprintf(texte, sizeof texte, "%d aéroports", n);
    gtk_label_set_text(GTK_LABEL(ui_w(fen_admin, "ae_t2_compte")), texte);
}

static void recherche_ae(void)
{
    if (chargement_ae || !fen_admin) return;
    GtkTreeView *vue = GTK_TREE_VIEW(ui_w(fen_admin, "ae_table_liste"));
    GtkListStore *liste = GTK_LIST_STORE(gtk_tree_view_get_model(vue));
    GtkComboBox *types = GTK_COMBO_BOX(ui_w(fen_admin, "ae_combo_f_type"));
    GtkComboBox *pays = GTK_COMBO_BOX(ui_w(fen_admin, "ae_combo_f_pays"));
    char *texte = gtk_editable_get_chars(GTK_EDITABLE(ui_w(fen_admin, "ae_entry_recherche")), 0, -1);
    char *type = NULL;
    char *pays_choisi = NULL;
    if (gtk_combo_box_get_active(types) > 0)
        type = gtk_combo_box_get_active_text(types);
    if (gtk_combo_box_get_active(pays) > 0)
        pays_choisi = gtk_combo_box_get_active_text(pays);

    compteur_ae(filtrer_aeroports("aeroports.txt", liste, texte, type, pays_choisi));
    g_free(type);
    g_free(texte);
    g_free(pays_choisi);
}

void gabarit_filtre(GtkWidget *w)
{
    if (g_str_has_prefix(nom_glade(w), "ae_combo_f_")) {
        recherche_ae();
        return;
    }
    gchar *t = gtk_combo_box_get_active_text(GTK_COMBO_BOX(w));
    if (t) g_print("[gabarit] filtre %s : %s\n", nom_glade(w), t);   /* VOTRE BACK : filtrer la liste */
    g_free(t);
}

void gabarit_recherche(GtkWidget *w)
{
    if (strcmp(nom_glade(w), "ae_entry_recherche") == 0) {
        recherche_ae();
        return;
    }
    g_print("[gabarit] recherche %s : \"%s\"\n", nom_glade(w), gtk_entry_get_text(GTK_ENTRY(w)));
}

void gabarit_action(GtkWidget *w)
{
    toast(w, FALSE, "Sélectionnez d'abord une ligne dans la liste");
}

/* ---------- fenêtres ---------- */

void actualiser_aeroports(void)
{
    GtkTreeView *vue = GTK_TREE_VIEW(ui_w(fen_admin, "ae_table_liste"));
    GtkTreeModel *modele = gtk_tree_view_get_model(vue);
    GtkComboBox *pays = GTK_COMBO_BOX(ui_w(fen_admin, "ae_combo_f_pays"));
    GtkTreeIter ligne;
    GList *vus = NULL;
    chargement_ae = TRUE;
    gtk_entry_set_text(GTK_ENTRY(ui_w(fen_admin, "ae_entry_recherche")), "");
    gtk_combo_box_set_active(GTK_COMBO_BOX(ui_w(fen_admin, "ae_combo_f_type")), 0);
    compteur_ae(afficher_aeroport("aeroports.txt", GTK_LIST_STORE(modele)));

    /* Reprendre chaque pays de la liste une seule fois. */
    filtre_remplir(fen_admin, &MODULES[indice_module("ae")]);
    if (gtk_tree_model_get_iter_first(modele, &ligne))
    {
        do {
            char *nom;
            gtk_tree_model_get(modele, &ligne, 4, &nom, -1);
            if (g_list_find_custom(vus, nom, (GCompareFunc)g_strcmp0))
                g_free(nom);
            else {
                gtk_combo_box_append_text(pays, nom);
                vus = g_list_prepend(vus, nom);
            }
        } while (gtk_tree_model_iter_next(modele, &ligne));
    }
    g_list_free_full(vus, g_free);
    chargement_ae = FALSE;
}

void gabarit_admin_ouvrir(void)
{
    static const char *codes[] = {"pa", "vo", "re", "pn", "av", "ae"};
    static const char *sous[] = {
        "Comptes, fidélité, statistiques et blocage — module 1",
        "Programmation et recherche des vols — module 2",
        "Réservations, prix et services — module 3",
        "Équipages, plannings et affectations — module 4",
        "Flotte, disponibilité et maintenance — module 5",
        "Aéroports et charge journalière — module 6",
    };
    static const char *ong[] = {"liste", "fiche", "affectation", "stats", "charge"};
    const char *titres_affectation[] = {"N° VOL", "DÉPART", "ARRIVÉE", "DATE"};
    int i, n;

    fen_admin = create_window_admin();
    ui_habiller(fen_admin);                                  /* le design, en une ligne */
    shell_admin = shell_attacher(fen_admin, "adm", codes, sous, 6, "admin", "AD");
    for (i = 0; i < NB_MODULES; i++) {
        const Module *m = &MODULES[i];
        onglets[i] = ui_onglets_attacher(fen_admin, m->p, ong, strcmp(m->p, "ae") == 0 ? 5 : 2);
        for (n = 0; n < 8 && m->colonnes[n]; n++) ;
        liste_vide(GTK_TREE_VIEW(Wp(fen_admin, m->p, "table_liste")), m->colonnes, n);

        gtk_container_forall(GTK_CONTAINER(Wp(fen_admin, m->p, "hbox_cartes")), vider_champs, NULL); /* combos statiques sur la 1re ligne */
        if (strcmp(m->p, "ae") == 0) {
            GtkComboBox *types = GTK_COMBO_BOX(ui_w(fen_admin, "ae_combo_f_type"));
            gtk_combo_box_append_text(types, "Tous");
            gtk_combo_box_append_text(types, "National");
            gtk_combo_box_append_text(types, "International");
            liste_vide(GTK_TREE_VIEW(ui_w(fen_admin, "ae_table_affectations")),
                       titres_affectation, 4);
            actualiser_aeroports();
        }
        else {
            filtre_remplir(fen_admin, m);
            gtk_label_set_text(GTK_LABEL(Wp(fen_admin, m->p, "t2_compte")), "Liste remplie par votre back");
        }
    }
    ui_indice(ui_w(fen_admin, "vol_entry_recherche"), "N° de vol, ville");
    ui_indice(ui_w(fen_admin, "res_entry_recherche"), "N° de réservation, CIN ou vol");
    ui_indice(ui_w(fen_admin, "pn_entry_recherche"), "Matricule, nom ou prénom");
    ui_indice(ui_w(fen_admin, "av_entry_recherche"), "Immatriculation ou modèle");
    ui_indice(ui_w(fen_admin, "ae_entry_recherche"), "ID, code IATA ou ville");
    shell_montrer(shell_admin);
}

void gabarit_admin_fermer(void)
{
    if (fen_admin == NULL) return;
    shell_liberer(shell_admin);
    shell_admin = NULL;
    fen_admin = NULL;
    connexion_revenir();
}

void gabarit_espace_ouvrir(const char *identifiant)
{
    static const char *codes[] = {"fi", "vo", "re", "pn", "ae"};
    static const char *sous[] = {
        "Solde de points, niveau et avantages — module 1",
        "Recherche par ville de départ, destination ou date — module 2",
        "Consulter et modifier ses réservations — module 3",
        "Planning et auto-affectation du personnel — module 4",
        "Rechercher un aéroport par ville ou par code IATA",
    };
    char ini[4];
    int i, n;

    fen_espace = create_window_espace();
    ui_habiller(fen_espace);
    ini[0] = g_ascii_toupper(identifiant[0]);
    ini[1] = ' ';
    if (identifiant[1] != '\0')
        ini[1] = g_ascii_toupper(identifiant[1]);
    ini[2] = '\0';
    shell_espace = shell_attacher(fen_espace, "esp", codes, sous, 5, identifiant, ini);
    for (i = 0; i < NB_MODULES; i++) {
        const Module *m = &MODULES[i];
        if (m->colonnes_espace[0] == NULL) continue;
        for (n = 0; n < 4 && m->colonnes_espace[n]; n++) ;
        liste_vide(GTK_TREE_VIEW(Wp(fen_espace, m->p, "table_eliste")), m->colonnes_espace, n);
    }
    liste_vide(GTK_TREE_VIEW(ui_w(fen_espace, "ae_table_eliste")),
               MODULES[indice_module("ae")].colonnes, 8);
    ui_indice(ui_w(fen_espace, "ae_entry_erecherche"), "Ville ou code IATA");
    shell_montrer(shell_espace);
}

void gabarit_espace_fermer(void)
{
    if (fen_espace == NULL) return;
    shell_liberer(shell_espace);
    shell_espace = NULL;
    fen_espace = NULL;
    connexion_revenir();
}

gboolean gabarit_touche(GtkWidget *fenetre, GdkEventKey *e)
{
    Shell *s = shell_de(fenetre);
    /* Alt+1 / Alt+2 : onglets Liste / Fiche de la page affichée (admin : page 0 = module 1, pages 1..5 = vol..ae) */
    if (fenetre == fen_admin && (e->state & GDK_MOD1_MASK) && (e->keyval == GDK_1 || e->keyval == GDK_2)
        && s && s->actif >= 1 && s->actif <= NB_MODULES) {
        if (e->keyval == GDK_1)
            ui_onglets_choisir(onglets[s->actif - 1], 0);
        else
            ui_onglets_choisir(onglets[s->actif - 1], 1);
        return TRUE;
    }
    return shell_touche(s, e);
}
