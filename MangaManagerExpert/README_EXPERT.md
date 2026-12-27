> **V4 :** véritable galerie illustrée, bandeau panoramique, 100 scènes originales, recherche dans la navigation et vidéo de démonstration actualisée. Consultez [la documentation V4](../MangaManagerFinal/docs/REFONTE_V4.md). Les visuels sont des illustrations thématiques originales, pas des affiches ou portraits officiels. Les captures et instructions ci-dessous décrivent aussi les jalons précédents.

# Manga Manager — extensions avancées : jalon 1

Cette version complète est indépendante d'ExtensionGraphique. Elle reprend
les fonctions de l'étape 12 et de l'interface Qt, ajoute des profils locaux,
les favoris, la progression et les recommandations, ainsi qu'un thème sombre
et clair. Ne pas écraser votre version validée.

## Installation Windows

Télécharger l'archive `MangaManager_Expert_1.zip` dans Téléchargements.
Fermer Manga Manager. Dans MSYS2 UCRT64 (Qt, CMake, Ninja et GCC déjà installés) :

    cd "/c/Users/HP/Desktop/Tp Manga Manager"
    unzip "/c/Users/HP/Downloads/MangaManager_Expert_1.zip" -d MangaManagerExpert
    cd MangaManagerExpert
    cp ../ExtensionGraphique/mangas.json mangas.json
    cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
    cmake --build build --target manga_graphique test_profils -j2
    ./build/test_profils.exe
    ./build/manga_graphique.exe

Si unzip n'est pas disponible, extraire avec l'Explorateur Windows dans un
nouveau dossier nommé MangaManagerExpert au même niveau qu'ExtensionGraphique.
Ne pas extraire deux fois dans un même dossier ; choisir un nouveau dossier.
Ne pas réinstaller Qt. Ne pas déplacer l'exécutable seul.

Les profils sont stockés dans `mangas.json.profils.json` et non dans
mangas.json. Chaque autre catalogue utilise son propre fichier de profils.
Le thème (sombre par défaut) est enregistré dans interface_graphique.ini.

## Tests manuels groupés

### A. Jeu de test indépendant (recommandé)

Depuis UCRT64 dans le dossier du nouveau projet :

    cp tests/mangas_test_etape12.json tests/mangas_expert_test.json
    ./build/manga_graphique.exe tests/mangas_expert_test.json

1. Dans Mon espace, Nouveau profil : Lecteur A. Saisir Aventure, Mystere dans
   Genres préférés. Enregistrer, fermer la boîte.
2. Dans le catalogue, sélectionner Les Archives du Vent (ID 101).
   Cliquer ☆ Favori ; vérifier ★ Favori. Cliquer sur le bouton de suivi
   (0 / 24...), saisir 6, OK. Le bouton affiche 6 / 24 · 25.0 % (ou 25,0 %).
3. Mon espace, Mes favoris : le titre doit apparaître. Mon suivi : 6 / 24.
   Recommandations : Aurore doit apparaître (les favoris sont exclus). Ce
   manga n'a ni genre ni total de chapitres renseignés ; la recommandation
   repose ici sur le score.
4. Nouveau profil : Lecteur B. Mes favoris et Mon suivi doivent être vides.
   Revenir au Lecteur A et constater que le favori et la progression sont
   conservés. Fermer la boîte, cliquer Thème : changer clair/sombre.
5. Quitter puis relancer EXACTEMENT le même fichier (ne pas recopier le
   fichier de test) :

    ./build/manga_graphique.exe tests/mangas_expert_test.json

   Vérifier le profil actif, le favori et le suivi.
6. Quitter, relancer `./build/manga_graphique.exe` et vérifier les 100 mangas.

### B. Tests automatisés

    ./build/test_profils.exe

Résultat : "Profils, isolation, favoris, progression, recommandations,
persistance et JSON invalide : OK". Autre possibilité : ctest --test-dir build
--output-on-failure. Le test compile sans Qt et garde ses assertions actives
même avec une compilation Release.

Test du modèle de l'étape 12 :

    cmake --build build --target manga_etape12 -j2
    python tests/test_etape12.py build/manga_etape12.exe

## Fonctionnement pédagogique

- ProfilLecture est une structure. Le set de favoris empêche les doublons ;
  la map associe un identifiant manga à un dernier chapitre.
- GestionProfils possède un vector de profils, avec indice actif. Il sérialise
  et relit le JSON, calcule la progression et fournit les recommandations.
- Progression = 100 × dernier chapitre lu / nombre total. Si inconnu, seul
  le nombre lu est affiché. 6 / 24 = 25 %.
- Recommandations : score du manga + 3 points par genre commun avec les
  préférences explicites ou les genres des favoris. Pas de modèles IA ni
  d'appel réseau. Les favoris et les mangas entièrement lus sont exclus.
  Si les genres manquent, on utilise seulement le score. Le catalogue réel
  est peu renseigné ; le résultat s'améliorera après enrichissement.
- InterfaceLecture.cpp contient les interactions Qt de cette extension.
  QSaveFile remplace le JSON des profils seulement après écriture réussie ;
  QLockFile et une comparaison de la source évitent l'écrasement concurrent.
  Un fichier de profils invalide reste préservé. Réouvrir le catalogue après
  une modification externe. Les profils sont locaux, sans comptes distants.
  Les mentions d'un manga supprimé restent dans le fichier de profils mais
  ne sont pas affichées ; ne pas réattribuer un ancien ID à un autre titre.
- InterfaceGraphique.cpp contient le thème et l'interface déjà validée.
  Le panneau médias devient défilant pour les écrans de petite taille.
- La copie de secours .bak du catalogue reste gérée par JsonManager.

## État de validation

Le test C++ du modèle de profils a été exécuté sur la machine de préparation.
Les nouvelles widgets Qt doivent être compilées et essayées sur Windows : les
en-têtes de développement Qt ne sont pas disponibles sur la machine de
préparation. Les captures de la version précédente ne prouvent pas que
cette nouvelle version graphique fonctionne.

À faire au jalon suivant : import API publique et cache hors ligne,
enrichissement du catalogue, musique de fond indépendante, finition du
design et documentation de la soutenance. Les médias fictifs de la version
précédente sont conservés. Les couvertures et pistes commerciales ne sont
pas fournies. Aucune promesse de note.
