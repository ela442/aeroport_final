# Module 6 Aéroports — Vérification du 30 décembre 2026

Branche locale `amelioration-aeroports` · C, GTK 2.24.32, Glade 2 · Carthage Airways

## Conclusion

Compilation et suite métier réussies. Les cinq pages administrateur et la consultation passager ont été chargées dans Glade 2 et exercées avec GTK. Les contrôles portent sur le projet local. Le module métier Vols du camarade reste indisponible, ce qui limite la validation intermodules.

## Méthode et protection des données

- Reconstruction forcée de toutes les unités de `Makefile.simple`. La cible `test-aeroport` compile les essais, crée ses propres fichiers temporaires, compare la sortie à `tests/attendu.txt` et vérifie la conservation de la fiche initiale.
- Pour les contrôles graphiques, des programmes temporaires ont piloté GTK sur écran, avec des copies des ressources et des données fictives. Quatre exécutions successives du binaire reconstruit ont utilisé le même dossier de test. Les autres parcours emploient les objets compilés du projet. Les clics, entrées et réponses aux dialogues ont été déclenchés par programme.
- Les ouvertures dans Glade ont utilisé une copie du XML courant. Aucune génération automatique du C. L’empreinte SHA-256 du fichier personnel `aeroports.txt` est identique avant et après. Aucun fichier d’affectation personnel créé par les tests.

## Résultats

| Exigence | Résultat | Observation |
|---|---|---|
| Compilation | Réussi | Création de src/carthage et exécution de la suite métier. |
| Ajout et affichage | Réussi | Fiche XYZ avec nom composé, huit colonnes, contrôle des doublons d’ID et de code sans distinction de casse. |
| Modification et boutons | Réussi | XYZ passe de 40, International, Fermé à 17, National, Ouvert. Les valeurs sont relues depuis le fichier et restaurées dans la fiche. |
| Suppression | Réussi | Annulation par Non, suppression par Oui, autre fiche conservée. |
| Recherche administrateur | Réussi | ID, code, ville partielle, filtres type et pays, réinitialisation, absence de résultat et données inchangées. |
| Anciennes données | Réussi | Six champs donnent National et Ouvert. Sept conservent le type et donnent Ouvert. Huit relisent le statut. Les noms composés et le pays « Zone 3 » restent lisibles. |
| Passager | Réussi | Sur 82 fiches, TUNIS donne 2 résultats, cdg avec espaces en donne 1, inconnue en donne 0. Champ vide, 82 lignes. Clic et Entrée, statut Fermé, absence de commande d’écriture. |
| Affectation | Réussi localement | Moins de deux aéroports ouverts désactive le bouton. Deux listes distinctes. Écriture et relecture de `42 TUN CDG 12/01/2028`. |
| Refus d’affectation | Réussi | ID nul ou répété, date impossible, code absent, aéroport fermé, même code avec casse différente, aucune sélection, saturation au départ et à l’arrivée, fichier incorrect. Autre jour accepté avec ID inédit. |
| Statistiques | Réussi | Du 31/12/2027 au 01/01/2028 inclus, TUN donne 2 départs et 1 arrivée, CDG donne 1 et 2. Même jour, période vide, dates inversées, février bissextile et fichier incorrect vérifiés. |
| Charge | Réussi | Maximum, vols, reste vérifiés avec 3/2/1, 3/0/3, 2/2/0, 1/2/0 et 0/0/0. Alerte à la limite et dépassement de 1. |
| Glade et C | Réussi | 156 identifiants ae_ administrateur et 9 passager uniques, associés dans interface.c. Les 25 et 2 signaux XML correspondants concordent avec les connexions C, les définitions et les prototypes. Les deux entrées de menu adm_nav_ae et esp_nav_ae ont aussi été contrôlées. |
| Navigation et défilement | Réussi | À 900 × 550, déplacements horizontaux et verticaux de 296 et 192 pixels dans GTK, 248 et 202 dans Glade. Bouton Supprimer accessible. Retour à l’origine dans GTK. Sur 82 lignes passager, les deux axes ont été déplacés. |
| Jour et Nuit | Réussi | Consultation passager, affectation, statistiques et charge exercées sous les deux thèmes. Navigation animée conservée. Aucune comparaison visuelle pixel par pixel. |
| Persistance | Réussi | Quatre démarrages du binaire, décrits ci-dessous. |
| Intégration Vols | Partielle | Structure affectation_ae et fichier affectations_aeroports.txt séparés. Pas de source métier Vols disponible pour confirmer l’existence du vol. |

## Persistance entre processus

1. La copie contient une fiche ancienne ABC. Ajout de XYZ, ID 51, International, statut 0, capacité 40. Arrêt de la boucle GTK puis fin du processus.
2. Nouvelle connexion, recherche de XYZ, vérification des choix enregistrés puis modification en National, statut 1, capacité 17. Fermeture.
3. Nouvelle connexion, contrôle des valeurs restaurées, refus puis confirmation de suppression. Fermeture.
4. Nouvelle connexion. XYZ introuvable et ABC toujours présente. Les affectations ont été relues en rouvrant leur onglet. Les quatre redémarrages portent sur les fiches aéroport.

## Correction et limites

- Correction ciblée dans `src/gabarit.c`. Le filtre recevait un texte GTK en lecture seule via un paramètre modifiable, ce qui déclenchait un avertissement de compilation. La recherche récupère maintenant une copie avec `gtk_editable_get_chars` et la libère avec `g_free`. Les contrôles de filtrage ont été rejoués. Aucune réécriture métier à cette étape.
- Les avertissements de dépréciation GTK 2 et gdk_pixbuf_unref, le module sonore canberra-gtk-module absent et les avertissements de Glade sur les anciens SpinButton persistent. Aucun arrêt provoqué pendant ces tests.
- Les 32 fonctions de src/aeroport.c et les 43 fonctions de src/callbacks.c sont couvertes par le guide. Le métier utilise les contrôles numériques existants, sans atoi, sscanf, static, const ni size_t explicites dans src/aeroport.c. Les types et conventions du gabarit GTK restent en place.
- L’ID numérique d’affectation est unique toutes dates confondues. À harmoniser avec les numéros alphanumériques du gabarit Vols et la date réelle du vol. Les autres modules complets ne sont pas présents pour un test d’intégration commun.
- Les trajets référencent les codes IATA. Modifier un code ou supprimer une fiche ne met pas à jour les trajets historiques. Une règle commune de blocage ou de migration reste à décider avant intégration. La connexion est un gabarit de démonstration.
- Les vérifications automatisées ne remplacent pas une revue visuelle de chaque animation, des textes et des tailles sur l’écran de soutenance.

## Reproduction

Depuis la racine du dépôt, lancer les commandes suivantes.

```bash
make -B -f Makefile.simple
make -f Makefile.simple test-aeroport
```

La cible de test ne lance pas les programmes graphiques temporaires. Pour reproduire les parcours à la main, utiliser la copie de démonstration et les étapes du [guide oral](GUIDE_ORAL.md). Ne pas exécuter directement le binaire de tests dans le dossier des données personnelles.
