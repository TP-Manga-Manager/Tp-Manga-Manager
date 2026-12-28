# Manga Manager — TP C++

Application de gestion d'un catalogue de 100 mangas, développée progressivement en C++17. Le projet comprend les douze étapes du TP et une extension graphique Qt 6. Le catalogue réel est inclus dans chaque jalon ; les petits catalogues fictifs servent uniquement à tester les fonctionnalités.

## Parcours du projet

| Étape | Fonctionnalité | Dossier |
| --- | --- | --- |
| 1 | Lecture manuelle, correction, tri et affichage | [Etape1](Etape1/) · [Schéma original](Etape1/Schema_flux_Etape1.webp) |
| 2 | Lecture JSON structurée et validation | [Etape2](Etape2/) |
| 3 | Modèle objet : Manga, Bibliotheque, Application | [Etape3](Etape3/) · [UML](Etape3/Diagramme_UML.png) |
| 4 | Navigation et menu interactif | [Etape4](Etape4/) |
| 5 | Recherche, classement, tris et filtres | [Etape5](Etape5/) |
| 6 | Métadonnées et fiches enrichies | [Etape6](Etape6/) |
| 7 | Couverture et vidéo | [Etape7](Etape7/) |
| 8 | Gestion du son | [Etape8](Etape8/) |
| 9 | Personnages et recherche | [Etape9](Etape9/) |
| 10 | Modes d'affichage | [Etape_10](Etape_10/) |
| 11 | Disposition du menu | [Etape_11](Etape_11/) |
| 12 | Ajout, modification, suppression et persistance JSON | [Etape_12](Etape_12/) |

Versions complémentaires : [Extension graphique](ExtensionGraphique/), [MangaManagerExpert](MangaManagerExpert/), puis **[MangaManagerFinal](MangaManagerFinal/)**, la version à présenter. Les fichiers de départ restent consultables dans [la version historique](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/tree/438ecf233f5c18c581798ccd6f6e44fbd98180b6/Original).

## Historique de progression

- [10 décembre 2026 — ajout des étapes 1 à 5](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/3e17f4b).
- [16 décembre 2026 — mise à jour de l'étape 5 et nettoyage](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/438ecf233f5c18c581798ccd6f6e44fbd98180b6).
- [26 décembre 2026 — ajout des étapes 6 à 12, des extensions, de la documentation et des tests](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/73a815270377917be2d45972de0dc6e5d9118ee1).

Les sources, les données et les captures des étapes 1 à 5 des premiers commits sont conservées à l'identique. La finalisation a ajouté le schéma de flux et sa documentation à l'étape 1 et retiré les exécutables générés, conformément au guide du TP. Les anciennes versions restent accessibles par les commits ci-dessus.

La numérotation des dossiers 10 à 12 utilise un séparateur pour que la liste soit dans l'ordre numérique sur GitHub, sans renommer les anciens dossiers.

## Interface graphique Manga Manager

La galerie horizontale conserve la présentation bleu nuit et violet : grand bandeau, six cartes visibles, recherche, Top 5, personnages et favoris. La bannière immersive et les cartes affichent les véritables visuels fournis par l’équipe, en conservant les couleurs bleu nuit et violet. Les anciennes illustrations fictives et les visuels attribués au mauvais titre ont été écartés.

- [Application Windows et instructions de téléchargement](MangaManager_Application/)
- [Répertoire des affiches fourni par l'équipe](MangaManagerFinal/docs/Liens_affiches_Manga_Manager.html) : 100 identifiants, 98 fiches avec au moins une référence (114 liens), deux fiches à vérifier.
- [Guide pour importer les affiches](MangaManagerFinal/docs/GUIDE_AFFICHES.md)
- [Compilation et démonstration](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/workflows/manga-manager.yml)

**État des visuels :** 69 affiches ou couvertures correspondant aux titres sur 100, récupérées des trois dossiers transmis et réaffectées quand nécessaire. Les 31 autres titres restent dans le catalogue et signalent « Affiche à compléter ». Après comparaison avec leurs sources promotionnelles, cinq affiches animées fournies remplacent les couvertures de Berserk, Grand Blue, March Comes in Like a Lion, Tokyo Revengers et Komi Can’t Communicate. La couverture du tome 1 de Noragami, retrouvée sous un identifiant erroné, est utilisée provisoirement. Le relevé distingue 22 visuels animés, 46 couvertures manga/manhwa et un visuel dont le type reste à confirmer. Les couvertures papier des titres adaptés restent provisoires en attendant les visuels appropriés ; toutes les saisons les plus récentes ne sont pas confirmées. Voir [le relevé des 100 visuels](MangaManagerFinal/docs/Etat_affiches.csv). Le bouton **Source de l'affiche** ouvre les références de l'équipe ; l'import local permet d'ajouter des fichiers autorisés en une fois. Les étapes 1 à 12 sont inchangées.

## Exécuter la version finale (Windows)

Prérequis : MSYS2 UCRT64, GCC compatible C++17, CMake ≥ 3.15, Ninja, Qt ≥ 6.2 avec Widgets, Multimedia, MultimediaWidgets et Network ; Python 3 pour les tests facultatifs. Utiliser le terminal UCRT64.

Depuis la racine du dépôt :

```bash
cd MangaManagerFinal
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
./build/manga_graphique.exe
```

Pour exécuter la console : `./build/manga_etape12.exe`. Pour compiler sans Qt : configurer un autre dossier avec `-DMANGA_GUI=OFF`. Les médias sont des ressources locales (PNG, MP4 et MP3) ; le lecteur Windows ou le backend multimédia Qt doit prendre en charge ces formats.

[Instructions détaillées, architecture et mode hors ligne](MangaManagerFinal/README_FINAL.md).

## Documentation et démonstration

- [Schéma du programme initial — image originale](Etape1/Schema_flux_Etape1.webp).
- [Diagramme UML de l'étape 3](Etape3/Diagramme_UML.png) et [fichier éditable](Etape3/Diagramme_UML.drawio).
- [UML et flux console final](Etape_12/docs/) ; [UML graphique](MangaManagerFinal/docs/Diagramme_UML_graphique.png) et [flux graphique](MangaManagerFinal/docs/Schema_graphique.png).
- Une seule vidéo : `Demonstration_MangaManager.mp4`, produite par le workflow à partir de l’application réelle et des visuels disponibles. Les anciennes vidéos sont conservées uniquement dans l’historique Git.
- [Captures d'écran historiques](MangaManagerFinal/docs/Captures/).
- [Bilan de vérification historique et versions](MangaManagerFinal/docs/RESULTATS_TESTS.md).

## Tests

Depuis `MangaManagerFinal` après compilation :

```bash
ctest --test-dir build --output-on-failure
python tests/test_etape12.py build/manga_etape12.exe
python tests/test_cas_limites.py build/manga_etape12.exe
```

Les scénarios testent les copies temporaires des catalogues, notamment les données absentes, doublons, fichiers invalides et sauvegardes. La démonstration hors ligne utilise un cache fictif ; l'import Jikan en ligne dépend du réseau. Les exécutables, profils personnels, caches de travail et sauvegardes générées ne sont pas versionnés.

