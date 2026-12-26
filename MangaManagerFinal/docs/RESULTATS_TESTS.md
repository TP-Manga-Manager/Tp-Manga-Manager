# Bilan de vérification du projet

## Contrôles de la dernière revue

| Contrôle | Résultat |
| --- | --- |
| Compilation C++17 des étapes 1 à 12 + console finale | 13 programmes compilés et démarrés |
| Tests automatisés de l'étape 12 | 12 scénarios réussis |
| Tests automatisés de la console finale | 12 scénarios réussis |
| Six cas limites du guide (fichier absent, JSON invalide, null, score absent, doublon, médias absents) | 6/6 |
| Profils, favoris, suivi, recommandations et persistance | Réussi |
| API : identité, cache, champs absents, conservation des données | Réussi |
| Catalogue final | 100 mangas chargés, aucun ignoré |
| Démonstration hors ligne sur Windows | Captures réelles : un résultat du cache, sept champs complétés, Aurore à 30 chapitres |
| Import en ligne sur Windows | Non validé : erreur de connexion observée |

Le code de production des 12 étapes et de la version finale envoyé par les étudiants reste inchangé. L'étape 1 produit deux avertissements de comparaison signé/non signé lors de la compilation avec -Wall -Wextra ; ils n'empêchent pas l'exécution. Le contrôle sur Linux ne remplace pas une recompilation de Qt/Windows, ni l'écoute des médias sur le PC de soutenance. La vidéo de démonstration et les captures fournies sont conservées.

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

## Reproduire les tests sur Windows

Suivre le [README final](../README_FINAL.md), puis lancer :

```bash
ctest --test-dir build --output-on-failure
python tests/test_etape12.py build/manga_etape12.exe
python tests/test_cas_limites.py build/manga_etape12.exe
```
