# Vérification finale du module Aéroports

20 décembre 2026 · C et GTK 2.24.32 · Carthage Airways

## Bilan

La compilation complète et les tests fonctionnels sur données temporaires ont réussi. Le rendu graphique reste à valider sur un écran. Aucun autre module fonctionnel n’a été modifié.

## Résultats

| Contrôle | Résultat et méthode |
|---|---|
| Compilation | Reconstruction complète de src/carthage réussie. Les en-têtes GTK 2 émettent des avertissements de dépréciation. |
| Ajout et validation | Le callback refuse un ID vide, négatif ou supérieur à G_MAXINT, un code alphanumérique, un nom blanc et une capacité de 2001. Les capacités 0 et 2000 passent. Un autre code avec un ID déjà utilisé est refusé. |
| Affichage | Contrôle des sept colonnes du GtkListStore, de l’ordre, des chargements répétés et des anciennes lignes sans type. |
| Modification | Sélection dans le TreeView, verrouillage de l’ID, présélection du type, changement de capacité et de type. Contrôle séparé du code, des accents et des champs composés. |
| Suppression | Absence de sélection, Non et fermeture sans suppression. Oui supprime uniquement la ligne choisie. Les réponses du dialogue ont été simulées. |
| Recherche | ID, code sans distinction de casse, ville partielle ou complète, plusieurs correspondances, absence de résultat. Comparaison du fichier octet par octet avant et après les recherches. |
| Filtres | Valeurs des ComboBox de type et de pays, combinaison avec le texte et réinitialisation. |
| Persistance | Trois exécutions successives d’un programme de test dans le même dossier temporaire. Ajout et modification, relecture et suppression, puis vérification de la disparition et du maintien de l’autre fiche. |
| Glade 2 | Validation XML avec la DTD locale glade-2.0.dtd. Les 78 identifiants du module sont uniques et référencés en C. Les 10 signaux correspondent aux callbacks. |
| Carthage Airways | Vérification des rôles de style du tableau, des champs, des boutons principaux, secondaires et de suppression dans le kit du projet. |
| Jour et nuit | Contrôle des palettes, des couleurs d’accent et du remplacement des variables de style. Bascule jour, nuit, jour et initialisation directe en nuit testées sans appliquer les styles à un écran. |

## Corrections

- Dans src/aeroport.c, l’unicité des codes à l’écriture et à l’affichage suit la même règle que la recherche. TUN et tun désignent le même code.
- Le lecteur essaie d’abord les champs séparés par des tabulations. Le test avec le pays fictif « Zone 3 » reproduisait une confusion entre le chiffre final et la capacité.
- Dans tests/test_aeroport.c, ajout des cas de régression correspondants et du doublon d’ID avec un code distinct.

## Limites

Le serveur X est inaccessible et Xvfb est absent. Les widgets GTK 2 ont été instanciés hors écran dans un programme temporaire utilisant les callbacks du projet. GTK et Pango ont émis des diagnostics liés à l’absence d’écran. Les notifications, la navigation visuelle, les réponses du dialogue et l’application graphique des styles ont été simulées. Les assertions sur les valeurs et le fichier ont réussi. Le redémarrage complet de la fenêtre, le rendu des deux thèmes, les clics réels, les dimensions de la barre de filtres et l’ouverture interactive dans Glade 2 restent à vérifier.

## Reproduction

Depuis la racine, la commande suivante reconstruit le programme et relance la suite permanente sur un dossier temporaire. Les contrôles supplémentaires de widgets et de palettes ont été exécutés séparément avec des programmes temporaires.

```sh
make -B -f Makefile.simple src/carthage test-aeroport
```

L’empreinte SHA-256 du fichier personnel aeroports.txt est identique avant et après les essais. Les programmes de test n’ont écrit que dans des dossiers temporaires.
