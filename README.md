# Manga Manager — TP C++

Application de gestion d'un catalogue de 100 mangas développée en C++17 et Qt 6. Le projet comprend les douze étapes du TP, une version console et une interface graphique. Les catalogues fictifs sont réservés aux tests.

## Télécharger et lancer l'application Windows

**[⬇ Télécharger Manga Manager — application portable (ZIP)](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/releases/download/v1.1/MangaManager_Application.zip)**

1. Télécharger le fichier ZIP.
2. Faire un clic droit sur le ZIP et choisir **Extraire tout**.
3. Dans le dossier extrait, double-cliquer sur **`Lancer_ApplicationMangaManager_app.bat`**.

Prérequis : Windows 64 bits et suffisamment d'espace libre pour l'extraction. Aucune installation de VS Code, de Qt ou de compilateur n'est nécessaire. Conserver le dossier `assets`, le catalogue et les DLL à côté de l'exécutable. Ne pas lancer directement depuis le ZIP.

[Version publiée](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/releases/tag/v1.1) · [Vérification du démarrage sous Windows](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/runs/52404606766)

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

Versions complémentaires : [Extension graphique](ExtensionGraphique/), [MangaManagerExpert](MangaManagerExpert/), et **[MangaManagerFinal](MangaManagerFinal/)** (version finale). Les fichiers de départ restent consultables dans [la version historique](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/tree/438ecf233f5c18c581798ccd6f6e44fbd98180b6/Original).

## Historique de progression

- [10 décembre 2026 — ajout des étapes 1 à 5](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/3e17f4b).
- [16 décembre 2026 — mise à jour de l'étape 5 et nettoyage](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/438ecf233f5c18c581798ccd6f6e44fbd98180b6).
- [26 décembre 2026 — ajout des étapes 6 à 12, des extensions, de la documentation et des tests](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/73a815270377917be2d45972de0dc6e5d9118ee1).

Les fichiers de compilation et les exécutables générés ne sont pas versionnés, conformément au guide du TP. Les jalons sont consultables dans l'historique Git.

## Interface graphique Manga Manager

L'interface comprend une galerie de six cartes visibles, des fiches détaillées, la recherche, le Top 5, les personnages et les favoris. Les couvertures sont affichées en respectant leurs proportions.

- [Application Windows et instructions de téléchargement](MangaManager_Application/)
- [Répertoire des couvertures papier](MangaManagerFinal/docs/Liens_affiches_Manga_Manager.html) : 100 identifiants, liens d’éditeurs et recherches ciblées par titre et auteur.
- [Guide pour importer les couvertures](MangaManagerFinal/docs/GUIDE_AFFICHES.md)
- [Compilation et démonstration](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/workflows/manga-manager.yml)

**État des médias :** 100/100 couvertures et 100/100 vidéos de présentation pour chacune des trois versions graphiques. Chaque vidéo est un MP4 silencieux de 20 secondes à partir des données du catalogue : couverture, titre, auteur, note, genres et synopsis complet. Ce ne sont pas des bandes-annonces officielles. Les médias fictifs utilisés par les tests restent présents. Voir [le relevé des titres](MangaManagerFinal/docs/Etat_affiches.csv). Les références existantes ne prouvent pas les droits d’usage des images ; vérifier les autorisations avant publication.

## Compiler la version finale depuis les sources (facultatif)

Prérequis : [MSYS2](https://www.msys2.org/) (UCRT64), GCC compatible C++17, CMake ≥ 3.15, Ninja, Qt ≥ 6.2 (Widgets, Multimedia, MultimediaWidgets, Network), nlohmann/json 3.11.3 (en-tête fourni). Python 3 est facultatif pour les tests.

Dans le terminal MSYS2 UCRT64, installer les dépendances si nécessaire :

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-multimedia
```

Depuis la racine du dépôt (ou double-cliquer sur `Lancer_MangaManagerFinal.bat` après extraction) :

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
- [Présentation du catalogue et des contrôles console au format MP4](Presentation_MangaManager.mp4) (présentation des données, pas une capture de l’interface Qt).
- [Démonstration historique](MangaManagerFinal/docs/Demonstration_historique.mp4). Pour produire une capture de l'interface Qt, lancer `Generer_Demonstration.bat` (Qt et FFmpeg requis).
- [Captures d'écran historiques](MangaManagerFinal/docs/Captures/).
- [Bilan de vérification historique et versions](MangaManagerFinal/docs/RESULTATS_TESTS.md).

## Tests

Depuis `MangaManagerFinal` après compilation :

```bash
ctest --test-dir build --output-on-failure
python tests/test_etape12.py build/manga_etape12.exe
python tests/test_cas_limites.py build/manga_etape12.exe
```

Les scénarios testent les copies temporaires des catalogues, notamment les données absentes, doublons, fichiers invalides et sauvegardes. Le [test de démarrage Windows du ZIP extrait](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/runs/52404606766) a réussi ; un test de lecture vidéo sous Linux reste en échec. La démonstration hors ligne utilise un cache fictif ; l'import Jikan en ligne dépend du réseau. Les exécutables, profils personnels, caches de travail et sauvegardes générées ne sont pas versionnés.

## Vérification et maintenance des médias

Depuis la racine : `python outils/verifier_medias.py`, `python outils/verifier_portraits.py` et `python outils/tester_etapes.py` (compilateur GCC nécessaire pour le dernier). La génération est facultative : les MP4 sont déjà inclus. Pour régénérer localement, installer Pillow et FFmpeg, puis exécuter `python outils/generer_videos.py --version ExtensionGraphique`. Les vidéos sont placées dans videos_nouvelles sans écraser les précédentes ; ajouter `--installer` seulement si vous souhaitez installer le lot. Les métadonnées et chemins du JSON sont conservés.

## Personnages et portraits

Le catalogue contient 104 personnages associés à leurs portraits locaux fournis par l’équipe, à partir de l’étape 9. 52 âges et 51 tailles ont été renseignés à partir de fiches référencées ; certaines sources sont secondaires et la valeur correspond à un moment de l’histoire, non à un âge actuel unique. Les autres champs restent non documentés. Voir [les références](MangaManagerFinal/assets/sources_personnages.json) et [la liste CSV](outils/liste_personnages.csv).

Si aucun portrait autorisé n’est disponible, la fiche montre des ses initiales. Pour utiliser une vraie image déjà autorisée, ouvrir l’onglet **Personnages**, sélectionner le personnage, cliquer sur **Modifier le personnage**, puis **Choisir un portrait autorisé** et enregistrer. Pour importer un lot dans les trois versions : consulter [le guide](MangaManagerFinal/docs/GUIDE_PERSONNAGES.md).

Pour tester le catalogue, lancer `Tester_MangaManagerFinal.bat` après installation des dépendances.

[Rapports de tests](rapports/) · [Vérifications et limites](MangaManagerFinal/README_FINAL.md#vérifications).
