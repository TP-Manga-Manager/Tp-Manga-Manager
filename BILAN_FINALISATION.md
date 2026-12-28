# Finalisation — TP Manga Manager

## Modifications effectuées

- Les étapes 1 à 8 et les sources C++ des étapes 9 à 12 sont conservées. Les données de personnages des étapes 9 à 12 sont synchronisées avec les trois extensions (104 portraits, 52 âges, 51 tailles).
- ExtensionGraphique, MangaManagerExpert et MangaManagerFinal utilisent les mêmes 100 enregistrements du catalogue enrichi, avec 100 couvertures présentes, 100 synopsis renseignés et 100 fiches vidéo MP4.
- Les 31 couvertures ajoutées par l'équipe ont été synchronisées dans les deux autres versions. Les fichiers de l'équipe sont associés par `mal_id`. Les liens de référence sont conservés ; la permission de diffusion et l'édition exacte des images restent à confirmer par l'équipe.
- Les 100 vidéos de présentation ont été régénérées à partir du titre, de l'auteur, du score, des genres, du synopsis et de la couverture existants. Chaque vidéo dure 20 secondes, est en 1280 × 720, H.264, sans son. Ce sont des fiches vidéo et non des bandes-annonces officielles. Le champ JSON `media.trailer` reste inchangé pour la compatibilité.
- Les fichiers fictifs `archives_du_vent` destinés aux tests et les pistes audio auparavant incluses sont conservés.
- Dans l'onglet Fiche, la couverture est placée à gauche des détails et du synopsis. Le lecteur vidéo a plus de hauteur, une barre de progression, un compteur de durée et une ouverture externe du MP4. Les bannières ont des motifs floraux discrets et les portraits s’affichent plus grands. Le bouton de lecture indique « Vidéo de présentation ». Le modèle métier, les fonctions de l'étape 12, les profils/favoris, la progression, les recommandations et l'API/cache ne sont pas remplacés.
- Les README, le tableau des couvertures, l'annuaire HTML et le workflow de vérification ont été actualisés. Les captures et la vidéo de l’ancienne compilation sont archivées. Une nouvelle présentation MP4 des données et tests console est fournie ; la capture de la véritable interface Qt doit être produite sur le PC Windows via Generer_Demonstration.bat.
- Les scripts `outils/generer_videos.py` et `outils/verifier_medias.py` rendent les médias reproductibles. Aucun dossier intermédiaire de cartes n'est nécessaire au fonctionnement.

## Lancer sur votre PC Windows

Extraire entièrement le ZIP. Ouvrir la racine du projet dans Visual Studio Code.
Si MSYS2 UCRT64 et Qt 6 sont déjà installés, double-cliquer sur `Lancer_MangaManagerFinal.bat` ou lancer dans le PowerShell :

```powershell
cd MangaManagerFinal
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target manga_graphique -j2
.\build\manga_graphique.exe
```

Pour tester ExtensionGraphique ou MangaManagerExpert, appliquer les mêmes commandes dans le dossier concerné.

## Vérifications effectuées ici

| Test | Résultat |
|---|---|
| Catalogue 100 titres uniques, 100 synopsis, chemins existants | OK sur les trois versions |
| Médias synchronisés et comparaison SHA-256 | OK |
| Présentation vidéo HD avec FFmpeg | 100 fichiers générés et vérifiés (codec, durée, résolution ; première image décodée) |
| Compilation C++17 de la console finale (GCC 14.2 sur Linux) | OK |
| CRUD / sauvegarde / doublons et annulations | 12 scénarios OK |
| Fichier absent / JSON invalide / null / score absent / ID dupliqué / médias absents | 6 cas OK |
| Profils, favoris, suivi, recommandations, persistance | OK |
| API et cache hors ligne, conservation des données | OK |
| Compilation et vérification visuelle de la nouvelle GUI Qt sur Windows | À effectuer sur votre PC |

Les tests console portent sur les classes métier dont les sources sont identiques dans les trois extensions ; ils ne démontrent pas la lecture multimédia dans chaque fenêtre Qt. Le service API distant n'a pas été testé. Aucun résultat ni capture de test Qt n'a été inventé.

## Vérifications manuelles avant le rendu

1. Lancer la version finale : vérifier 100/100 couvertures, sélectionner notamment Oshi no Ko, Wind Breaker, Sakamoto Days et Gachiakuta.
2. Tester la fiche, les genres, le synopsis, la galerie, la recherche par ID et titre, le tri, les filtres et la navigation.
3. Ouvrir la vidéo de présentation ; vérifier lecture, pause et arrêt. Tester également l'audio indépendant avec la piste fournie.
4. Sur le catalogue fictif de tests uniquement : ajouter, modifier et supprimer manga/personnage ; redémarrer et vérifier le JSON et la sauvegarde.
5. Expert/Final : tester les favoris, les profils, la progression, les recommandations et les thèmes. Final : vérifier l'API hors ligne et l'ambiance.
6. Confirmer les droits de diffusion des ressources et mettre à jour la démonstration générale seulement après vérification de l'interface réelle.

## À expliquer à la soutenance

Le JSON contient les métadonnées et les chemins relatifs. C++ charge le catalogue, `Bibliotheque` organise les mangas, et l'interface Qt affiche les données sans réécrire les 100 fiches. Qt Multimedia lit le MP4 associé au manga. Le script de génération parcourt le tableau `data` une fois et produit une vidéo par ID. Les opérations de sauvegarde restent dans le modèle et le gestionnaire JSON, ce qui maintient la continuité avec l'étape 12.
