# Bibliothèques et tests

## Bibliothèques et versions

| Composant | Version / rôle |
| --- | --- |
| C++ | C++17 |
| GCC | 14.2.0 sur la machine de revue ; 16.2.0 observé lors de la compilation Windows de la version Expert |
| nlohmann/json | 3.11.3 (en-tête inclus, MIT) |
| Qt | 6 ; minimum 6.2 selon CMakeLists.txt (Widgets, Multimedia, MultimediaWidgets, Network) |
| Jikan | API v4 ; cache local et métadonnées |
| Windows | ShellExecute et MCI/winmm pour la console |
| CMake | 3.15 minimum selon CMakeLists.txt |
| Ninja | Générateur conseillé sous MSYS2 |
| Python | 3.12.16 pour la vérification locale des scripts |
| Git | 2.56.1 lors de la revue |

Pour relever les versions exactes sur le PC de soutenance : `g++ --version`, `cmake --version`, `ninja --version`, `git --version`, `pacman -Q mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-multimedia`.

## Vérifications consignées

Les scénarios sont adaptés aux fonctions réellement disponibles à chaque étape.

| Dossier | Compilation | Scénarios |
|---|---|---|
| Etape1 | OK | 1/1 OK |
| Etape2 | OK | 1/1 OK |
| Etape3 | OK | 1/1 OK |
| Etape4 | OK | 4/4 OK |
| Etape5 | OK | 4/4 OK |
| Etape6 | OK | 5/5 OK |
| Etape7 | OK | 5/5 OK |
| Etape8 | OK | 6/6 OK |
| Etape9 | OK | 6/6 OK |
| Etape_10 | OK | 7/7 OK |
| Etape_11 | OK | 8/8 OK |
| Etape_12 | OK | 8/8 OK |
| ExtensionGraphique | OK | 8/8 OK |
| MangaManagerExpert | OK | 8/8 OK |
| MangaManagerFinal | OK | 8/8 OK |

## Contrôles complémentaires effectués

| Contrôle | Résultat |
|---|---|
| Catalogue C++ réel : ID uniques et chargement | 100 mangas, 0 ignoré |
| Personnages, fichiers et références — dès l’étape 9 | 104/104 PNG lisibles, correspondance des ID et empreintes vérifiée |
| Données de personnages | 52 âges, 51 tailles ; références et repères narratifs |
| Couvertures | 100/100 PNG lisibles dans les trois extensions |
| Vidéos individuelles | 100/100 MP4, H.264, 1280 × 720, 20 s ; décodage à mi-parcours |
| Synchronisation médias | Empreintes identiques dans les trois versions graphiques |
| Synopsis, titre et genres présents | 100/100 |
| Recherche | Par titre, ID, casse, genre et absence de résultat : OK |
| Tris et filtres | ID, titre, chapitres, score, multi-critères, score minimal, classement : OK |
| CRUD et sauvegarde | 12 scénarios réussis pour l’étape 12 et pour chacune des 3 extensions console |
| Cas limites | 6 réussis : absence du fichier, JSON invalide, null, score absent, ID dupliqué, médias absents |
| Profils | Isolation, favoris, progression, recommandations, persistance : OK |
| API hors ligne | Identité, cache, conservation des données et réponses invalides : OK |

Les logs bruts et le relevé JSON sont dans [rapports/](../../rapports/). Le contrôle de la correspondance des portraits est un contrôle par identifiant ; il ne certifie pas l’identité visuelle de chaque dessin. Les synopsis et genres ont été contrôlés pour leur présence, pas révisés ligne à ligne avec les œuvres originales. Les références des âges et tailles sont officielles ou secondaires ; elles ne sont pas universelles pour tous les arcs. Les autres champs restent non renseignés plutôt qu’inventés.

## Tests non exécutés ici

Les dépendances de développement Qt 6 et son backend de lecture ne sont pas disponibles dans l’environnement Linux de vérification. Les changements graphiques (portraits plus grands, thème floral, lecteur chronologique) ont été préparés dans les sources mais n’ont pas été compilés ni exécutés ici dans une vraie fenêtre Qt. Les contrôles métier et le décodage FFmpeg ne remplacent pas les essais des widgets ni du son. L’API distante n’a pas été testée.

## Exécution des tests

Après compilation selon le [README principal](../../README.md#installation-et-compilation), depuis `MangaManagerFinal` :

```bash
ctest --test-dir build --output-on-failure
python tests/test_etape12.py build/manga_etape12.exe
python tests/test_cas_limites.py build/manga_etape12.exe
```

Depuis la racine, `python outils/tester_etapes.py` vérifie les étapes console. Les fichiers du catalogue de test sont séparés du catalogue réel.

## Sources et ressources

- [Qt 6](https://doc.qt.io/qt-6/), [nlohmann/json](https://github.com/nlohmann/json), [Jikan API v4](https://docs.api.jikan.moe/).
- Les médias fictifs Archives du Vent sont des ressources du TP. L'ambiance instrumentale `assets/audio/ambiance_lecture.mp3` a été générée via Sound pour le projet.
- [Couvertures et références](GUIDE_AFFICHES.md) ; [portraits et références](GUIDE_PERSONNAGES.md). Vérifier les autorisations de diffusion.
- L'étape 6 s'appuie aussi sur le modèle enrichi observé dans le dépôt d'une camarade, selon la documentation d'origine.

## Vérifications manuelles par étape

- Étapes 1 à 5 : compiler les dossiers indépendamment (C++17), vérifier les captures, la recherche par titre/ID et le tri.
- Étape 6 : lancer `Lancer.bat`, afficher la fiche ID 13 et essayer un JSON invalide.
- Étape 7 : ouvrir une couverture et une fiche vidéo, tester un chemin manquant.
- Étape 8 : lecture, pause, reprise, arrêt et volume sous Windows.
- Étape 9 : rechercher le personnage Casca, vérifier les valeurs inconnues et les portraits.
- Étape 10 : tester les commandes texte f11, esc et q ; le résultat dépend du terminal.
- Étape 11 : changer la position du menu (haut, bas, gauche, droite) et redimensionner le terminal.
- Étape 12 : ajouter, modifier et supprimer dans une copie du JSON ; quitter et recharger.
