# Manga Manager — TP C++

Application de gestion d'un catalogue de 100 mangas, développée progressivement en C++17. Le projet comprend les douze étapes du TP et une extension graphique Qt 6. Le catalogue réel est inclus dans chaque jalon ; les petits catalogues fictifs servent uniquement à tester les fonctionnalités.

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

Versions complémentaires : [Extension graphique](ExtensionGraphique/), [MangaManagerExpert](MangaManagerExpert/), puis **[MangaManagerFinal](MangaManagerFinal/)**, la version à présenter. Les fichiers de départ restent consultables dans [la version historique](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/tree/438ecf233f5c18c581798ccd6f6e44fbd98180b6/Original).

## Historique de progression

- [10 décembre 2026 — ajout des étapes 1 à 5](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/3e17f4b).
- [16 décembre 2026 — mise à jour de l'étape 5 et nettoyage](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/438ecf233f5c18c581798ccd6f6e44fbd98180b6).
- [26 décembre 2026 — ajout des étapes 6 à 12, des extensions, de la documentation et des tests](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/commit/73a815270377917be2d45972de0dc6e5d9118ee1).

Les sources, les données et les captures des étapes 1 à 5 des premiers commits sont conservées à l'identique. La finalisation a ajouté le schéma de flux et sa documentation à l'étape 1 et retiré les exécutables générés, conformément au guide du TP. Les anciennes versions restent accessibles par les commits ci-dessus.

La numérotation des dossiers 10 à 12 utilise un séparateur pour que la liste soit dans l'ordre numérique sur GitHub, sans renommer les anciens dossiers.

## Interface graphique Manga Manager

La galerie horizontale conserve la présentation bleu nuit et violet, avec des accents rose et de petits motifs floraux dans le bandeau : grand bandeau, six cartes visibles, recherche, Top 5, personnages et favoris. La bannière affiche le livre entier, sur un fond issu des couleurs de la couverture ; les cartes conservent ses proportions naturelles, en conservant les couleurs bleu nuit et violet. Les anciennes illustrations fictives et les visuels attribués au mauvais titre ont été écartés.

- [Application Windows et instructions de téléchargement](MangaManager_Application/)
- [Répertoire des couvertures papier](MangaManagerFinal/docs/Liens_affiches_Manga_Manager.html) : 100 identifiants, liens d’éditeurs et recherches ciblées par titre et auteur.
- [Guide pour importer les couvertures](MangaManagerFinal/docs/GUIDE_AFFICHES.md)
- [Compilation et démonstration](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/workflows/manga-manager.yml)

**État des médias :** 100/100 couvertures et 100/100 vidéos de présentation pour chacune des trois versions graphiques. Chaque vidéo est un MP4 silencieux de 20 secondes à partir des données du catalogue : couverture, titre, auteur, note, genres et synopsis complet. Ce ne sont pas des bandes-annonces officielles. Les médias fictifs utilisés par les tests restent présents. Voir [le relevé des titres](MangaManagerFinal/docs/Etat_affiches.csv). Les références existantes ne prouvent pas les droits d’usage des images ; vérifier les autorisations avant publication. Les étapes 1 à 8 conservent leur contenu précédent. Les étapes 9 à 12 partagent les nouvelles fiches de personnages et leurs portraits avec les extensions.

## Compiler la version finale depuis les sources (facultatif)

Prérequis : MSYS2 UCRT64, GCC compatible C++17, CMake ≥ 3.15, Ninja, Qt ≥ 6.2 avec Widgets, Multimedia, MultimediaWidgets et Network ; Python 3 pour les tests facultatifs. Utiliser le terminal UCRT64.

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
- [Présentation du catalogue et des contrôles console au format MP4](Presentation_MangaManager.mp4) : nouvelle vidéo incluse, réalisée avec les données actuelles et un extrait d’une fiche vidéo. Elle ne constitue pas une capture de l’interface Qt.
- La démonstration précédente est archivée et explicitement marquée historique dans `MangaManagerFinal/docs/Demonstration_historique.mp4`. Double-cliquer sur `Generer_Demonstration.bat` (Qt et FFmpeg requis) produit la nouvelle vidéo depuis la vraie application, incluant les fiches Naruto et Sasuke et la lecture intégrée. Le workflow GitHub produit également cette vidéo après compilation. Les 100 MP4 individuels restent inclus dans les trois versions.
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


## Vérification et maintenance des médias
Depuis la racine : `python outils/verifier_medias.py`, `python outils/verifier_portraits.py` et `python outils/tester_etapes.py` (compilateur GCC nécessaire pour le dernier). La génération est facultative : les MP4 sont déjà inclus. Pour régénérer localement, installer Pillow et FFmpeg, puis exécuter `python outils/generer_videos.py --version ExtensionGraphique`. Les vidéos sont placées dans videos_nouvelles sans écraser les précédentes ; ajouter `--installer` seulement si vous souhaitez installer le lot. Les métadonnées et chemins du JSON sont conservés.

Pour comprendre les modifications et préparer la soutenance, consultez [le bilan de finalisation](BILAN_FINALISATION.md).


## Personnages et portraits

Le catalogue contient 104 personnages. Les 104 portraits fournis par l’équipe sont déjà importés et associés par identifiant ; ils sont présents dès l’étape 9 et dans les trois versions graphiques. Aucune importation supplémentaire n’est nécessaire. 52 âges et 51 tailles ont été renseignés à partir de fiches référencées ; certaines sources sont secondaires et la valeur correspond à un moment de l’histoire, non à un âge actuel unique. Les autres champs restent non documentés plutôt que d’inventer des valeurs. Voir [les références](MangaManagerFinal/assets/sources_personnages.json) et [la liste CSV](outils/liste_personnages.csv).

Si aucun portrait autorisé n’est disponible, la fiche montre des initiales graphiques originales, et non un faux portrait. Pour utiliser une vraie image déjà autorisée, ouvrir l’onglet **Personnages**, sélectionner le personnage, cliquer sur **Modifier le personnage**, puis **Choisir un portrait autorisé** et enregistrer. Pour importer un lot dans les trois versions : consulter [le guide](MangaManagerFinal/docs/GUIDE_PERSONNAGES.md).

Pour tester le véritable catalogue, lancer `Tester_MangaManagerFinal.bat`. Le rapport Qt est généré sur l’ordinateur local. Le rapport fourni dans le ZIP distingue les contrôles réalisés des tests restant à exécuter sur Windows.

[Rapport des tests de la version actuelle](RAPPORT_TESTS_ACTUEL.md).
