# Module 6 · Aéroports — Guide de soutenance

## Présentation en trente secondes

« L’administrateur gère les aéroports et affecte un départ et une arrivée à un vol. Le passager consulte les aéroports par ville ou code IATA. Les affectations servent à calculer les statistiques d’une période et la charge d’une journée. Je conserve les données dans deux fichiers texte. »

Pour expliquer une action, suivre toujours le même trajet. Un widget émet un signal, GTK appelle une fonction appelée *callback*, le callback lit les champs et appelle la fonction métier, puis il actualise l’écran.

## Démonstration sans risque pour les données personnelles

Depuis Bash, créer une copie de démonstration avec ses propres fichiers. Exécuter ces commandes dans le même terminal. Conserver le chemin affiché pour rouvrir la même copie.

```bash
cd ~/aeroport_final
make -B -f Makefile.simple
demo=$(mktemp -d)
echo "$demo"
cp -r pixmaps src/carthage "$demo/"
cd "$demo"
./carthage
```

Le programme lit les fichiers dans le dossier courant. La copie démarre vide. Pour la relancer depuis ce dossier, utiliser `./carthage` ou `./carthage --nuit`. Ne jamais lancer la démonstration d’écriture depuis le dossier contenant les données personnelles.

1. **Connexion.** Dans le gabarit, entrer `admin` et un mot de passe non vide. Ouvrir Aéroports avec le menu ou Ctrl+6. Montrer les cinq onglets. Ctrl+B replie le menu et Ctrl+T change le thème.
2. **Ajout.** Cliquer sur Nouveau avant chaque saisie. Créer les trois fiches du tableau ci-dessous. Dans Liste, montrer les huit colonnes. Essayer un autre ID avec le code `tun` pour montrer le refus du doublon.
3. **Recherche et modification.** Chercher `Tunis`, filtrer par pays et type, réinitialiser. Double-cliquer sur ORY, montrer l’ID verrouillé, le type National et la case décochée. Cocher, enregistrer, rouvrir, puis remettre ORY fermé. Quitter complètement et relancer la copie pour montrer la persistance.
4. **Affectation.** ORY fermé est absent des listes. Essayer TUN vers TUN, puis enregistrer le vol 42 de TUN vers CDG le 12/01/2028. Réessayer 42 pour montrer le doublon. Enregistrer 43 de CDG vers TUN le même jour. Le vol 44 de TUN vers CDG doit être refusé car TUN est complet.
5. **Statistiques.** Sélectionner TUN et le 12/01/2028 dans les deux calendriers. Attendre 1 départ, 1 arrivée, 2 vols. Inverser deux dates différentes pour montrer le contrôle.
6. **Charge.** Pour TUN le 12/01, montrer 2 vols sur 2, reste 0 et alerte. Le 13/01, montrer 0 vol et 2 disponibles. Pour illustrer le dépassement, réduire temporairement la capacité de TUN à 1 dans cette copie puis revenir au 12/01. Rétablir 2 ensuite.
7. **Passager.** Se déconnecter. Entrer un autre identifiant, par exemple `12345678`, et un mot de passe non vide. Ouvrir Aéroports ou Ctrl+5. Chercher `Paris` puis `cdg` avec Entrée. Chercher `ZZZ` pour montrer le message sans résultat. Aucun bouton d’écriture.
8. **Suppression.** Revenir en administrateur, sélectionner ORY, ouvrir Modifier puis Supprimer. Répondre Non puis Oui. Vérifier que seules les deux fiches utilisées dans les affectations restent. Éviter de supprimer ou de renommer un code lié à l’historique.

| ID | Code | Nom | Ville | Pays | Capacité | Type | Ouvert |
|---|---|---|---|---|---:|---|---|
| 11 | TUN | Tunis Carthage | Tunis | Tunisie | 2 | International | Oui |
| 12 | CDG | Charles de Gaulle | Paris | France | 5 | International | Oui |
| 13 | ORY | Orly | Paris | France | 4 | National | Non |

## Retrouver les écrans dans Glade 2

Dans un autre terminal, ouvrir `cd ~/aeroport_final && glade-2 carthage.glade`. Double-cliquer sur la fenêtre puis utiliser les onglets natifs ou l’arborescence. Les menus animés fonctionnent dans le programme compilé. Glade montre les conteneurs et les widgets. Les lignes des tableaux, leurs colonnes et les choix dynamiques viennent du C. Enregistrer le XML avec Ctrl+S. Éviter la génération automatique du C qui écraserait les adaptations manuelles.

**Tronc administrateur** à suivre avant chacun des cinq chemins du tableau.

```text
window_admin / adm_vbox_racine / adm_hbox_corps / adm_vbox_contenu /
adm_scroll_pages / adm_viewport_pages / adm_notebook_pages /
ae_vbox_module / ae_notebook_onglets
```

| Onglet | Suite du chemin jusqu’au widget |
|---|---|
| Liste | `ae_carte_liste / ae_vbox_liste / ae_scroll_liste / ae_table_liste` |
| Ajouter / Modifier | `ae_vbox_fiche / ae_hbox_type / ae_check_ouvert`. Les deux boutons radio sont dans la même boîte. Les champs sont sous `ae_vbox_fiche / ae_hbox_cartes`. |
| Affectation | `ae_carte_affectation / ae_vbox_affectation / ae_hbox_affectation / ae_vbox_depart / ae_champ_depart / ae_combo_depart`. Pour l’autre liste, remplacer les trois suffixes `depart` par `arrivee`. |
| Statistiques | `ae_carte_stats / ae_vbox_stats / ae_hbox_periode / ae_vbox_debut / ae_calendar_debut`. Pour la fin, remplacer les deux suffixes `debut` par `fin`. |
| Charge journalière | `ae_carte_charge / ae_vbox_charge / ae_hbox_jour / ae_vbox_jour / ae_calendar_charge` |

**Passager** dans la cinquième page de la fenêtre espace.

```text
window_espace / esp_vbox_racine / esp_hbox_corps / esp_vbox_contenu /
esp_scroll_pages / esp_viewport_pages / esp_notebook_pages /
ae_carte_epage / ae_vbox_epage
```

Continuer par `ae_hbox_erecherche / ae_champ_erecherche / ae_entry_erecherche` pour la saisie ou `ae_scroll_eliste / ae_table_eliste` pour les résultats. Les entrées du menu se trouvent sous `adm_hbox_corps / adm_sidebar_menu / adm_vbox_nav / adm_nav_ae` et `esp_hbox_corps / esp_sidebar_menu / esp_vbox_nav / esp_nav_ae`. Le bouton de confirmation de suppression est créé en C à la demande.

## Rôle des fichiers

| Fichier | Ce que je montre |
|---|---|
| `carthage.glade`, `carthage.gladep` | Arbre XML, propriétés et signaux, puis options du projet Glade. Les fichiers .bak sont des copies. |
| `src/main.c` | Initialise GTK, le thème et la boucle des événements. |
| `src/interface.c/.h` | Construit les trois fenêtres, relie les signaux et associe les identifiants aux widgets. Le programme ne relit pas le XML au lancement. |
| `src/support.c/.h` | Retrouve les widgets et les images de `pixmaps/`. |
| `src/connexion.c/.h` | Oriente vers l’administration ou l’espace passager. C’est une connexion de démonstration. |
| `src/callbacks.c/.h` | Fonctions appelées par les événements et leurs prototypes. |
| `src/gabarit.c/.h` | Initialise les pages et les colonnes, gère les filtres et réinitialise les fiches. |
| `src/ui_shell.c/.h`, `ui_theme.c/.h`, `ui_anim.c/.h` | Navigation et onglets, couleurs et styles, animations et notifications. |
| `src/aeroport.h`, `src/aeroport.c` | Structures, prototypes et chemin des affectations, puis contrôles, fichiers, recherches et calculs. |
| `aeroports.txt`, `affectations_aeroports.txt` | Fiches et trajets. Le second fichier apparaît au premier enregistrement réussi. |
| `Makefile.simple`, `Makefile.am`, `src/Makefile.am`, `configure.in`, `autogen.sh` | Compilation directe ou configuration Autotools du projet. |
| `tests/test_aeroport.c`, `tests/attendu.txt`, `RAPPORT_TESTS_AEROPORTS.md` | Assertions, sortie console attendue et bilan des vérifications. |

## Données et fonctions métier de src/aeroport.c

La structure `aeroport` conserve ID, capacité, code, nom, ville, pays, type et statut. L’ordre du fichier est différent. Exemple de fiche simple puis de trajet dans les deux fichiers respectifs.

```text
11 TUN Carthage Tunis Tunisie 2 International 1
42 TUN CDG 12/01/2028
```

Une fiche à six champs reçoit National et Ouvert. À sept champs, le type est conservé et le statut vaut 1. À huit champs, 0 signifie Fermé et 1 Ouvert. Les tabulations permettent de garder les espaces internes. `affectation_ae` contient un ID numérique, deux codes et une date.

| Fonction | Explication orale |
|---|---|
| `entier_positif_aeroport` | Vérifie les chiffres et la limite avant multiplication. Accepte zéro. |
| `convertir_entier_aeroport` | Convertit un texte déjà validé en accumulant les chiffres en base 10. |
| `texte_aeroport_valide` | Vérifie que le champ est non vide, terminé et sans séparateur interdit. |
| `aeroport_valide` | Contrôle la fiche, le code, les champs, la capacité, le type et le statut. |
| `espace_aeroport` | Reconnaît les blancs et fins de ligne. |
| `lire_nombre_aeroport` | Lit un entier signé sans dépassement et avance la position. |
| `separateur_aeroport` | Vérifie puis consomme le séparateur attendu. |
| `lire_champ_aeroport` | Copie un champ jusqu’au séparateur dans la limite du tableau. |
| `lire_format_aeroport` | Décode les six premiers champs selon le séparateur choisi. |
| `lire_aeroport` | Essaie les tabulations puis les espaces, complète type et statut, valide et conserve éventuellement la ligne originale. Renvoie 1, 0 en fin de fichier ou −1 en cas d’erreur. |
| `ecrire_aeroport` | Écrit les huit champs, avec tabulations si un nom contient des espaces. |
| `enregistrer_aeroport` | Recopie vers un fichier temporaire, vérifie les doublons, applique le changement puis remplace l’original par rename si tout réussit. |
| `ajouter_aeroport` | Demande l’ajout avec l’ID interne −1 réservé à cette opération. |
| `modifier_aeroport` | Remplace la ligne de l’ID demandé par la nouvelle fiche. |
| `supprimer_aeroport` | Transmet NULL comme nouvelle fiche pour omettre la ligne ciblée. |
| `chercher_dans_fichier_aeroport` | Parcourt les fiches par ID ou code. Une fiche avec id égal à −1 indique un échec. |
| `chercher_aeroport` | Recherche par identifiant. |
| `chercher_code` | Recherche le code sans distinguer minuscules et majuscules. |
| `aeroport_deja_affiche` | Détecte un ID ou un code déjà présent dans le modèle. |
| `ajouter_ligne_aeroport` | Ajoute une ligne de huit textes et traduit le statut en Ouvert ou Fermé. |
| `rechercher_ville` | Avec GTK, cherche une partie de ville sans tenir compte de la casse. En console, compare la ville entière. NULL demande toutes les villes. |
| `afficher_aeroport` | Affiche toutes les fiches en réutilisant la recherche sans ville. |
| `filtrer_aeroports` | Combine texte, type et pays. Un nombre cible l’ID. Trois lettres peuvent correspondre au code et à une partie de ville. |
| `date_affectation_valide` | Vérifie le format JJ/MM/AAAA et la validité du jour avec g_date_valid_dmy. |
| `lire_affectation` | Lit et valide une ligne de trajet. Même convention 1, 0, −1 que pour les fiches. |
| `verifierAffectation` | Vérifie deux codes de trois caractères distincts sans tenir compte de la casse. |
| `erreur_affectation` | Vérifie ID, date, codes, existence, ouverture, doublon et capacité des deux côtés. Renvoie un message ou NULL. |
| `affecter_aeroports` | Contrôle le trajet puis ajoute la ligne au fichier des affectations. |
| `statistiques_periode_ae` | Compare les dates en AAAAMMJJ, bornes incluses, et remplit deux compteurs par adresse. |
| `statistiques_aeroport` | Réutilise ce calcul sur toute la période pour la sortie console. |
| `compter_vols_jour` | Compte chaque trajet du jour touchant le code au départ ou à l’arrivée. Fichier absent signifie zéro, erreur de lecture −1. |
| `verifier_capacite` | Accepte si le nombre lu est valide et strictement inférieur à la capacité. L’ouverture est vérifiée séparément. |

## Callbacks et fonctions d’interface

Dans Glade, sélectionner le widget puis ouvrir ses signaux. Dans le C, `g_signal_connect` relie le signal au callback et `lookup_widget` retrouve un widget par son identifiant. Le préfixe `ae_` distingue notre module. Les onglets sont numérotés de 0 à 4.

| Callback de callbacks.c | Action à expliquer |
|---|---|
| `on_adm_page_changed` | Remet les deux barres de défilement à l’origine. |
| `on_ae_page_changed` | Réinitialise le défilement et recharge les choix de la page ouverte. Désactive Affecter si moins de deux aéroports sont ouverts ou si la lecture échoue. |
| `on_gabarit_nouveau_clicked` | Efface la fiche et ouvre la page d’ajout. |
| `on_gabarit_vider_clicked` | Réinitialise la fiche, déverrouille l’ID et rétablit National, Ouvert et 40 vols. |
| `on_gabarit_recherche_changed` | Relance la recherche pendant la saisie. |
| `on_gabarit_filtre_changed` | Réapplique la recherche avec le nouveau type ou pays. |
| `on_ae_reset_clicked` | Réinitialise recherche et filtres, puis recharge la liste. |
| `on_ae_btnf_modifier_clicked` | Ouvre la ligne sélectionnée dans la fiche. |
| `on_ae_table_liste_row_activated` | Ouvre la fiche par double-clic ou activation clavier. |
| `on_ae_btnp_enregistrer_clicked` | Valide les entrées et lit les boutons. Sans id-original, ajoute. Avec id-original, modifie puis actualise la liste. |
| `on_ae_btnd_supprimer_clicked` | Vérifie la sélection et l’ID, demande confirmation puis supprime uniquement sur Oui. |
| `on_ae_recherche_passager` | Le clic ou Entrée remplit le tableau en lecture seule. Une saisie numérique seule est refusée et le champ vide donne toute la liste. |
| `on_ae_onglet_affectation_press` | Ouvre la page 2 avec l’animation. |
| `on_ae_affecter_clicked` | Lit le numéro, la date et les codes choisis. Enregistre ou explique le refus, puis recharge le tableau en cas de réussite. |
| `on_ae_onglet_stats_press` | Ouvre la page 3. |
| `on_ae_stats_change` | Efface les chiffres si l’aéroport, le jour ou le mois change. |
| `on_ae_calculer_clicked` | Valide l’ordre des dates, calcule puis affiche départs, arrivées et somme. |
| `on_ae_onglet_charge_press` | Ouvre la page 4. |
| `on_ae_charge_change` | Efface les résultats de l’ancienne sélection. |
| `on_ae_calcul_charge_clicked` | Lit le code et le jour. Affiche capacité, vols et reste. Si saturation, affiche aussi une notification animée. |

### Fonctions auxiliaires

- `lire_texte_ae` contrôle la taille, les caractères interdits et les blancs. `entier_valide_ae` délègue le contrôle numérique. Le formulaire accepte un ID d’aéroport à partir de 0, trois lettres IATA et une capacité de 0 à 2 000. Le vol exige un ID positif.
- `ouvrir_fiche_ae` lit les huit colonnes, verrouille l’ID et restaure les champs. `g_object_set_data_full` mémorise la copie de l’ID sous la clé `id-original`. `g_object_get_data` la retrouve.
- `remplir_combos_ae` charge les codes ouverts dans les deux listes indépendantes. `afficher_affectations_ae` relit les quatre colonnes du fichier des trajets.
- `charger_aeroports_ae` remplit les listes de consultation, y compris pour les aéroports fermés. `date_calendrier_ae` produit une date comparable en AAAAMMJJ.
- Dans gabarit.c, `liste_vide` prépare les colonnes, `actualiser_aeroports` recharge les fiches et les pays, `recherche_ae` combine les filtres et `compteur_ae` indique le nombre de lignes. `onglet_aeroport` demande la transition animée.

### Callbacks partagés du gabarit

| Fonction | Rôle |
|---|---|
| `on_cnx_entry_login_activate` | Entrée place le curseur sur le mot de passe. |
| `on_cnx_entry_mdp_activate`, `on_cnx_btnp_connecter_clicked` | Valident la connexion par Entrée ou clic. |
| `on_cnx_btnf_quitter_clicked`, `on_window_connexion_delete_event` | Quittent la boucle GTK. |
| `on_nav_button_press_event` | Sélectionne la rubrique du menu. |
| `on_icone_burger_button_press_event` | Replie ou déplie le menu. |
| `on_bascule_theme_button_press_event` | Change la palette Jour ou Nuit. |
| `on_btnf_deconnexion_clicked` | Ferme la fenêtre de session. |
| `on_window_admin_destroy`, `on_window_espace_destroy` | Libèrent la navigation de la session correspondante et reviennent à la connexion. |
| `on_window_admin_key_press_event`, `on_window_espace_key_press_event` | Transmettent les raccourcis clavier. |
| `on_gabarit_enregistrer_clicked`, `on_gabarit_supprimer_clicked`, `on_gabarit_action_clicked` | Déclenchent les actions génériques des autres pages. Aéroports possède ses propres callbacks d’écriture. |

## Instructions C et GTK à expliquer en montrant le code

| Outil | Explication |
|---|---|
| GtkEntry | `gtk_entry_get_text` donne le texte appartenant à GTK. `gtk_editable_get_chars(champ, 0, -1)` donne une copie complète à libérer avec `g_free`. `gtk_entry_set_text` remplit le champ. |
| GtkCheckButton | `gtk_toggle_button_get_active` lit 1 ou 0. `gtk_toggle_button_set_active` restaure le statut. La case est lue au clic sur Enregistrer. |
| GtkRadioButton | Même famille de fonctions. National et International sont groupés, donc un seul est actif. Le statut reste indépendant. |
| GtkComboBox | `gtk_combo_box_append_text` ajoute un code. `gtk_combo_box_get_active` donne son indice ou −1. `gtk_combo_box_get_active_text` donne une copie à libérer. `gtk_combo_box_set_active(combo, -1)` efface la sélection. |
| GtkCalendar | `gtk_calendar_get_date(cal, &annee, &mois, &jour)` demande des guint. Janvier vaut 0. Ajouter 1 au mois. Pour les statistiques, calculer `annee * 10000 + (mois + 1) * 100 + jour`. Pour la charge, formater en JJ/MM/AAAA avec snprintf. |
| GtkSpinButton | Valider le texte avant `gtk_spin_button_update`. Lire l’entier avec `gtk_spin_button_get_value_as_int` et le restaurer avec `gtk_spin_button_set_value`. |
| GtkTreeView | La vue affiche le GtkListStore. `gtk_list_store_clear` vide le modèle, `gtk_list_store_append` crée une ligne et `gtk_list_store_set` la remplit. `gtk_tree_selection_get_selected` fournit le modèle et le GtkTreeIter. `gtk_tree_model_get` lit les colonnes de 0 à 7. −1 termine la liste d’arguments. |
| GtkScrolledWindow | Les barres automatiques couvrent les tableaux. Un GtkViewport permet aussi de faire défiler les pages complètes. |
| GtkLabel et dialogue | `gtk_label_set_text` met à jour un résultat. `gtk_dialog_run` attend la confirmation et `gtk_widget_destroy` ferme le dialogue. `anim_toast` affiche un message temporaire. |

En C, `aeroport a = {0}` initialise tous les champs. `char code[4]` réserve trois lettres et le caractère final nul. `sizeof` donne la place disponible. Vérifier la longueur avant `strcpy`. `strcmp` vaut 0 en cas d’égalité. `g_ascii_strcasecmp` ignore la casse ASCII. `g_strstrip` retire les blancs aux extrémités.

`fopen` ouvre le fichier, `fgets` lit une ligne, `fprintf` écrit les valeurs formatées et `fclose` termine l’accès. Le mode r lit, wx crée sans écraser un fichier existant, a+ lit et ajoute en fin. `&departs` transmet une adresse et `(*departs)++` augmente le compteur chez l’appelant. Les signatures GTK gardent leurs types imposés. Les fonctions internes du gabarit peuvent utiliser static et les textes GTK en lecture seule peuvent utiliser const.

## Questions du professeur

**Pourquoi deux fichiers ?** Une fiche décrit un aéroport. Une affectation relie deux codes à un vol daté. Plusieurs vols peuvent partager un aéroport.

**Comment éviter un doublon ?** Je compare l’ID et le code sans distinguer la casse pour le code. Pour un trajet, l’ID du vol est unique dans tout le fichier, même à une autre date.

**Pourquoi le bouton Affecter est-il grisé ?** Il faut deux aéroports ouverts et des fichiers lisibles. Le contrôle est répété à l’enregistrement.

**Pourquoi ne pas comparer directement les dates JJ/MM/AAAA ?** Le jour passerait avant l’année. Avec AAAAMMJJ, le 31 décembre 2027 précède bien le 1er janvier 2028.

**Comment distinguer statistiques et charge ?** Les statistiques séparent les deux sens sur un intervalle inclusif. La charge additionne les mouvements d’un jour et compare le résultat à la capacité. Le reste ne descend jamais sous zéro.

**Comment protéger les anciennes fiches ?** La lecture fournit les valeurs manquantes. La modification passe par un fichier temporaire et conserve les autres lignes.

**Comment intégrer Vols ?** Garder le type affectation_ae et son fichier séparé. Convenir d’un identifiant commun avec le camarade, vérifier le vol et sa date dans son module et préciser si le numéro se répète. Le gabarit montre TU712 tandis que notre identifiant est un entier.

**Que reste-t-il à sécuriser ?** Les trajets référencent des codes IATA. Renommer ou supprimer une fiche utilisée peut rendre son historique inaccessible. La connexion de démonstration et la consultation sans boutons d’écriture ne constituent pas une authentification de production.
