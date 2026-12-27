# Expliquer la gestion des aéroports

## Exemple à présenter

« Je saisis une fiche et je clique sur Enregistrer. GTK appelle alors la fonction associée au bouton. Elle lit les champs et vérifie les valeurs. Si la capacité dépasse 2 000, elle affiche un message et s’arrête avant de modifier le fichier. »

1. Dans `src/callbacks.c`, repère `on_ae_btnp_enregistrer_clicked`. La fonction `entier_valide_ae` parcourt le texte avec une boucle `for`. Elle vérifie chaque chiffre avant de contrôler la limite.
2. Si la fiche possède déjà un identifiant d’origine, le bouton appelle `modifier_aeroport`. Sinon, il appelle `ajouter_aeroport`.
3. Dans `src/aeroport.c`, les deux fonctions utilisent `enregistrer_aeroport`. La boucle `while` lit les fiches une par une. Elle recopie les fiches à conserver dans un fichier temporaire et vérifie les doublons. Pour une modification, elle écrit la nouvelle fiche à la place de l’ancienne. Pour un ajout, elle écrit la fiche à la fin.
4. Si tout réussit, le fichier temporaire remplace l’original. La fonction renvoie 1 et le tableau est actualisé. En cas d’échec, elle renvoie 0.

## Du clic à la fonction

Un callback est une fonction que GTK appelle après une action. Par exemple, le bouton `ae_btnp_enregistrer` émet le signal `clicked`. GTK appelle alors `on_ae_btnp_enregistrer_clicked`. Le fichier `callbacks.h` annonce les fonctions et leurs paramètres. Le fichier `callbacks.c` contient les instructions exécutées. Les connexions sont visibles dans `src/interface.c`.

### Les cinq callbacks propres aux Aéroports

| Action | Callback | Ce que je peux expliquer |
|---|---|---|
| Modifier | `on_ae_btnf_modifier_clicked` | Je retrouve le tableau avec `lookup_widget`. La fonction `ouvrir_fiche_ae` vérifie la sélection et remplit la fiche. Sans sélection, elle affiche un message. |
| Double-clic ou activation au clavier | `on_ae_table_liste_row_activated` | Je sélectionne la ligne indiquée par GTK avec `gtk_tree_selection_select_path`, puis j’ouvre la même fiche que pour Modifier. |
| Enregistrer | `on_ae_btnp_enregistrer_clicked` | Je contrôle la saisie et je lis le type choisi. Si un ID d’origine est mémorisé, je modifie la fiche. Sinon, je l’ajoute. Les deux opérations actualisent la liste en cas de succès. Seule la modification vide ensuite la fiche et revient à la liste. |
| Supprimer | `on_ae_btnd_supprimer_clicked` | Je lis l’ID et le code dans le tableau. Si une fiche est ouverte et que son ID diffère, je bloque la suppression. Je demande confirmation. Seul « Oui » autorise la suppression. En cas de succès, je recharge la liste et je vide la fiche. |
| Réinitialiser les filtres | `on_ae_reset_clicked` | J’appelle `actualiser_aeroports` pour effacer la recherche, rétablir les filtres, recharger le tableau, reconstruire la liste des pays et mettre à jour le compteur. |

### Les quatre callbacks partagés utilisés par cette page

Ils transmettent les actions à `src/gabarit.c`. Ces fonctions sont aussi utilisées par les autres modules.

- `on_gabarit_nouveau_clicked` prépare une fiche vide et ouvre son onglet.
- `on_gabarit_vider_clicked` efface la fiche et la sélection, oublie l’ancien ID et rend le champ ID modifiable. La capacité revient à 40 et le type à National.
- `on_gabarit_recherche_changed` relance la recherche quand le texte change. Un nombre désigne un ID. Le programme recherche aussi par ville et essaie le code IATA pour un texte de trois octets.
- `on_gabarit_filtre_changed` réapplique le texte, le type et le pays quand une des deux listes déroulantes change. Le premier choix désactive le filtre correspondant.

## Comment lire les instructions GTK

```c
GtkWidget *champ = lookup_widget(widget, "ae_entry_nom");
const char *texte = gtk_entry_get_text(GTK_ENTRY(champ));
```

La première ligne retrouve le champ grâce à son nom Glade. La seconde indique à GTK que ce widget est une zone de saisie et lit son contenu. Le texte appartient à GTK. Pour le conserver dans la structure, je vérifie sa taille avant de le copier.

| Élément | Fonctions et rôle |
|---|---|
| Entry | `gtk_entry_get_text` lit le texte. `gtk_entry_set_text` le remplit. `gtk_editable_set_editable` verrouille ou déverrouille l’ID. |
| RadioButton | `gtk_toggle_button_get_active` vérifie si le bouton est coché. `gtk_toggle_button_set_active` coche le type enregistré. Les deux boutons appartiennent au même groupe. |
| SpinButton | Je lis le texte avant que GTK ajuste le nombre. Après validation, `gtk_spin_button_update` applique la saisie et `gtk_spin_button_get_value_as_int` donne l’entier. À l’ouverture, `gtk_spin_button_set_value` règle le nombre et le texte d’origine reste visible même si une ancienne valeur dépasse la limite. |
| ComboBox | `gtk_combo_box_get_active` donne la position du choix. `gtk_combo_box_get_active_text` donne une copie du texte choisi. `gtk_combo_box_set_active` sélectionne une position. |
| TreeView | `gtk_tree_view_get_selection` donne la sélection. `gtk_tree_selection_get_selected` indique si une ligne est sélectionnée et fournit le modèle et un repère de ligne, le `GtkTreeIter`. |
| Dialogue | `gtk_message_dialog_new` crée la question. `gtk_dialog_add_button` ajoute les réponses. `gtk_dialog_set_default_response` choisit Non par défaut. `gtk_dialog_run` attend la réponse et `gtk_widget_destroy` ferme la boîte. |
| Messages | `gtk_label_set_text` change le titre. `anim_toast` est une fonction du projet qui affiche un message temporaire. |

## Les contrôles à retenir

- `lire_texte_ae` refuse les champs trop longs, les tabulations et les retours à la ligne. `strcpy` copie le texte vérifié. `g_strstrip` enlève les espaces aux extrémités. Un texte devenu vide est refusé.
- `entier_valide_ae` vérifie chaque chiffre avec une boucle. `g_ascii_strtoull` lit un entier large pour vérifier la limite avant de le convertir en `int`. L’ID va de 0 à `G_MAXINT`. La capacité va de 0 à 2 000.
- Le code IATA doit contenir trois lettres de A à Z, en majuscules ou minuscules. `g_ascii_isalpha` teste chaque lettre. Un type doit être choisi.

## Pourquoi garder ces écritures ?

- `gtk_tree_model_get(modele, &ligne, 0, &id, 1, &code, -1)` lit deux colonnes. Le signe `&` donne l’adresse où placer chaque résultat. Le `-1` termine la liste. Les colonnes 2 à 6 correspondent au nom, à la ville, au pays, à la capacité et au type.
- `g_object_set_data_full` attache la copie de l’ID au champ sous le nom `id-original`. `g_object_get_data` la retrouve même si la sélection change. GTK libère cette copie quand elle est remplacée, effacée ou quand le widget est détruit. Les autres textes copiés depuis le modèle sont libérés avec `g_free`.
- `aeroport a = {0}` initialise tous les nombres et tableaux à zéro. `sizeof a.code` donne les quatre octets disponibles, dont un pour la fin du texte.
- `gpointer data` permet à GTK de transmettre une donnée supplémentaire. `(void) data` indique que le callback ne l’utilise pas. On garde le paramètre pour respecter la signature du signal.

## Questions possibles

**Comment supprimer une fiche ?** La fonction reçoit son identifiant et un pointeur `NULL` pour la nouvelle fiche. Quand elle trouve la ligne, elle passe à la suivante sans la recopier.

**Pourquoi deux formats de lecture ?** Les anciennes fiches utilisent des espaces. Pour garder un nom comme « Paris Charles de Gaulle » dans un seul champ, le programme utilise des tabulations comme séparateurs. Si le type est absent, il choisit « National ».

**Comment fonctionne la recherche ?** Dans le tableau GTK, « tun » peut retrouver « Tunis ». Dans le terminal, la recherche par ville exige le nom exact. Un filtre numérique recherche un identifiant. Trois lettres peuvent aussi désigner un code IATA.

## Vérifier le projet

Depuis le dossier du projet, exécuter `make -f Makefile.simple test-aeroport` pour les tests, puis `make -f Makefile.simple` et `./src/carthage` pour ouvrir l’application.
