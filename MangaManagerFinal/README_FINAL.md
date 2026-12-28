> **Interface actuelle :** galerie, fiche couverture + synopsis, 100 couvertures et 100 vidéos locales de présentation (20 s, HD, sans son), références et import par identifiant. Les médias fictifs de test restent séparés.

# Manga Manager — version finale

Application C++17 / Qt 6 avec catalogue JSON, version console et graphique.
Ce jalon rassemble les extensions du guide : profils, favoris, suivi, recommandations, statistiques, API/cache,
musique de fond, galerie, thèmes et tests.

## Installation et compilation

Prérequis : Windows, MSYS2 UCRT64, compilateur C++17 (GCC), CMake,
Ninja et Qt 6.2 ou supérieur (Widgets, Multimedia, MultimediaWidgets et Network).
Python 3 est facultatif pour les tests. Lancer le terminal **MSYS2 UCRT64**.
Dans le dossier `MangaManagerFinal` du projet téléchargé :

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/manga_graphique.exe
```

Le catalogue de 100 mangas se trouve dans `mangas.json`. Les jeux de données fictifs se trouvent dans `tests/`. Le dossier de compilation
est créé localement. Lancer le programme depuis ce dossier de sources pour
résoudre les chemins relatifs des médias.

En cas de boucle Ninja, vérifier la date/heure de Windows et reconfigurer
dans un nouveau répertoire de compilation. Si Qt Network manque, vérifier
l'installation Qt 6 de la même chaîne UCRT64.

## Vérifications

Les 12 étapes console et la console finale ont été compilées sur Linux avec GCC 14.2 (C++17). Les tests de sauvegarde, les cas limites, les profils et les tests API/cache ont réussi lors de la revue historique. La compilation Windows et les trois tests C++ ont réussi le 28 décembre. Le démarrage de l'exécutable depuis le ZIP extrait, sans environnement de développement, est validé par [le test de publication](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/runs/52404606766).

Limites : le test de lecture du fichier vidéo Naruto sous Qt/Linux a échoué lors de [cette exécution](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/runs/52359516841). La lecture sur un poste Windows reste à vérifier. L'import Internet dépend de la connexion et n'a pas été validé lors du test utilisateur précédent.

Voir [les résultats de tests](docs/RESULTATS_TESTS.md) et les [instructions de démonstration](../README.md#documentation-et-démonstration).

### 1. Galerie et ambiance

Ouvrir le projet avec le vrai catalogue. La galerie est la vue par défaut.
Le bouton **Liste** revient au tableau; **Galerie** affiche les cartes.
Cliquer sur différentes cartes : la fiche doit suivre la sélection.
Une couverture manquante est signalée sans image de substitution. Une image locale autorisée peut
toujours être associée au manga (Modifier > Couverture, chemin relatif
assets/images/...). Les valeurs inconnues restent explicites.
Cliquer **Ambiance**, **Lecture / reprise**, fermer la petite fenêtre.
Naviguer : la musique doit continuer. Elle a son propre lecteur, volume et
commandes. Pause/reprise/arrêt. La coupure globale dans Médias coupe aussi
l'ambiance, mais changer de manga n'arrête pas l'ambiance.
Le volume est mémorisé, la lecture ne démarre pas automatiquement.

### 2. Import hors ligne déterministe dans un catalogue fictif

Quitter ; exécuter :

    cp tests/mangas_test_etape12.json tests/mangas_api_test.json
    mkdir -p tests/mangas_api_test.json.cache_jikan
    cp tests/cache_demo/102.json tests/mangas_api_test.json.cache_jikan/
    ./build/manga_graphique.exe tests/mangas_api_test.json

Sélectionner Aurore (ID 102). Cliquer **Enrichir les fiches**. Cocher
**Mode hors ligne (cache uniquement)** et garder **Manga sélectionné**.
Lancer l'import. Le bilan doit signaler une fiche lue du cache et des
champs manquants enrichis. Cliquer **Oui** à la confirmation.
Aurore doit avoir 30 chapitres, Auteur fictif et Genres Aventure, Mystere.
Le fichier de cache de test est fictif et n'est pas un résultat réel de Jikan.
Relancer le même catalogue de test et vérifier la sauvegarde. Ne pas utiliser les IDs fictifs en mode en ligne.

### 3. Import en ligne (sur copie du vrai catalogue)

Quitter puis préparer une copie du catalogue :

    cp mangas.json tests/mangas_api_test.json
    ./build/manga_graphique.exe tests/mangas_api_test.json

Sélectionner un manga connu du catalogue dont l'auteur manque.
Cliquer **Enrichir les fiches** > Manga sélectionné, ne pas cocher Mode hors
ligne, Lancer l'import. Lire le bilan puis accepter si les champs indiqués
conviennent. Si Internet fonctionne et que l'identité est vérifiée, les champs
absents devraient être complétés. Vérifier les données, le nombre 100 et le
score déjà saisi. Si connexion indisponible/incohérence, l'ancienne fiche
reste intacte. Réessayer plus tard ou consulter les données déjà en cache.

Puis **Enrichir les fiches** > Tout le catalogue pour traiter l'ensemble.
L'application effectue au maximum une requête à la fois, avec 1,3 s entre
requêtes en ligne et délai maximal de 12 s. Compter plusieurs minutes selon
connexion/quotas. En cas de 429, d'erreur réseau ou serveur, l'import reste
en mode cache pour le reste du lot. Les imports ne sont enregistrés dans le
catalogue qu'après la confirmation de l'utilisateur.
Les noms/titres, notes, chapitres et autres métadonnées existants sont
conservés (aucun remplacement automatique). Si l'identifiant ET le titre
ne concordent pas, la fiche est ignorée. Les profils locaux ne sont pas envoyés.
Les notices explicitement adultes ne sont pas enrichies, ni de contenu
protégé téléchargé. Certains champs peuvent rester non renseignés et
des valeurs peuvent différer de MyAnimeList si elles existaient déjà.
Les genres de la source peuvent être en anglais (ex. Action, Adventure).
Aucune couverture ou synopsis d'éditeur n'est récupéré.

Les entrées du cache normalisé sont sous mangas.json.cache_jikan/,
réutilisées prioritairement. Même sans réseau, le catalogue et les métadonnées
déjà enregistrées restent disponibles. On peut importer les entrées restantes
du cache via le mode hors ligne. Un champ ajouté au catalogue est sauvegardé
par JsonManager (transaction, .bak). Le cache n'est pas le catalogue.

### 4. Démonstration et livrables

- Code complet, CMakeLists.txt, json.hpp, données de test, médias fictifs,
  README et schémas UML/flux dans docs/.
- Le catalogue réel de 100 mangas est inclus.
- Garder les données personnelles de profils hors Git (le .gitignore exclut
  profils et fichiers de test de travail, caches et compilations).
- [Présentation et démonstration](../README.md#documentation-et-démonstration). Les tests Qt peuvent être reproduits sur Windows.
- Pour vérifier la version console :
    cmake --build build --target manga_etape12 -j2
    python tests/test_etape12.py build/manga_etape12.exe
- Pour les cas limites : python tests/test_cas_limites.py build/manga_etape12.exe
- Pour les tests C++ : ctest --test-dir build --output-on-failure
- Noter les versions réelles pour le rapport :
    g++ --version
    cmake --version
    ninja --version
    pacman -Q mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-multimedia

## Architecture et explication

- Manga, Personnage : modèles. Bibliotheque : collection et JSON.
- Application/InterfaceConsole : version console inchangée.
- JsonManager : sauvegarde transactionnelle du catalogue + .bak.
- InterfaceGraphique : widgets, navigation, table/galerie, recherche, médias.
- ProfilLecture / GestionProfils : profils, set des favoris, map ID -> dernier
  chapitre, calcul de pourcentage et score de recommandation.
- InterfaceLecture : contrôle Qt, QSaveFile des données personnelles.
- ApiManga : bibliothèque C++ de validation des métadonnées, testable sans Qt.
- InterfaceApi : QNetworkAccessManager, cache QSaveFile, annulation et
  confirmation de l'enrichissement.
- InterfaceAmbiance : lecteur QMediaPlayer distinct de la piste manga.
- MediaService : vérification des chemins relatifs autorisés, MediaService
  interdit de sortir du projet par chemin absolu ou lien symbolique.

## Sources et licences

- Qt 6 : https://doc.qt.io/qt-6/
- Jikan API v4 (tiers, non affilié à MyAnimeList) :
  https://docs.api.jikan.moe/ ; https://api.jikan.moe/v4/manga/{id}
- JSON for Modern C++ : json.hpp 3.11.3, licence MIT dans l'en-tête.
- Médias fictifs Archives du Vent créés pour le TP.
- assets/audio/ambiance_lecture.mp3 : ambiance instrumentale originale générée
  pour ce projet via Sound, 20 secondes, légère atténuation du début et de
  la fin pour la répétition. Aucune musique du commerce.
- Vignettes graphiques : formes géométriques et texte générés dans Qt.
- Aucun fichier commercial téléchargé. Ajouter uniquement vos ressources
  personnelles ou autorisées.

## Correction des personnages
Voir [le guide d’import des portraits et de documentation des données](docs/GUIDE_PERSONNAGES.md).
Les 104 portraits fournis par l’équipe figurent dans assets/images/personnages et sont associés aux fiches du catalogue. 52 âges et 51 tailles figurent dans le JSON avec leurs références. Les initiales ne servent plus qu’en cas de fiche future sans image. Le lecteur comporte une barre chronologique et un bouton pour ouvrir le fichier MP4 dans le lecteur externe.
La présentation MP4 des données et des tests console est fournie à la racine. Pour enregistrer la démonstration réelle de la nouvelle interface Qt, lancer `Generer_Demonstration.bat` à la racine du projet. L’ancienne démonstration est archivée sous le nom `docs/Demonstration_historique.mp4`.
