# Manga Manager — TP C++

Application de consultation et de gestion de 100 mangas, réalisée en C++17 avec une extension graphique Qt.

## Organisation

- [Étapes 1 à 4](Etape1/) : analyse du programme, JSON, POO et menu ([2](Etape2/), [3](Etape3/), [4](Etape4/)).
- [Étapes 5 à 9](Etape5/) : recherche et tri, fiches, médias, audio et personnages ([6](Etape6/), [7](Etape7/), [8](Etape8/), [9](Etape9/)).
- [Étapes 10 à 12](Etape_10/) : plein écran, navigation, gestion et sauvegarde ([11](Etape_11/), [12](Etape_12/)).
- [Extension graphique](ExtensionGraphique/), [version Expert](MangaManagerExpert/) et [version finale](MangaManagerFinal/).
- [Code initial](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/tree/438ecf233f5c18c581798ccd6f6e44fbd98180b6/Original).

## Application Windows

[**Télécharger et lancer l'application**](MangaManager_Application/)

## Installation et compilation

Pour compiler les sources sous Windows, ouvrir le terminal MSYS2 UCRT64. Installer les dépendances :

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-multimedia
```

Depuis la racine du projet :

```bash
cd MangaManagerFinal
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
./build/manga_graphique.exe
```

La version console se lance avec `./build/manga_etape12.exe`. Les vidéos MP4 et l'audio MP3 nécessitent un backend prenant en charge ces formats.

## Documentation et tests

- [Schéma initial](Etape1/Schema_flux_Etape1.webp), [UML de l'étape 3](Etape3/Diagramme_UML.png), [UML final](MangaManagerFinal/docs/Diagramme_UML_graphique.png) et [schéma final](MangaManagerFinal/docs/Schema_graphique.png).
- [Dictionnaire JSON](Etape6/CATALOGUE.md) et [bibliothèques et tests](MangaManagerFinal/docs/RESULTATS_TESTS.md).
- [Présentation du catalogue et de la console](Presentation_MangaManager.mp4) ; [démonstration graphique et compilations](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/workflows/manga-manager.yml).

Les vidéos individuelles sont des fiches de présentation, non des bandes-annonces officielles. Les [sources des couvertures](MangaManagerFinal/docs/GUIDE_AFFICHES.md) et [portraits](MangaManagerFinal/docs/GUIDE_PERSONNAGES.md) sont répertoriées ; les droits d'usage restent à confirmer.
