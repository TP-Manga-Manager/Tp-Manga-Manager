> **V4 :** véritable galerie illustrée, bandeau panoramique, 100 scènes originales, recherche dans la navigation et vidéo de démonstration actualisée. Consultez [la documentation V4](../MangaManagerFinal/docs/REFONTE_V4.md). Les visuels sont des illustrations thématiques originales, pas des affiches ou portraits officiels. Les captures et instructions ci-dessous décrivent aussi les jalons précédents.

# Manga Manager — extension graphique (Qt 6)

Version de départ du parcours B du guide TP. Elle conserve l'étape 12 console
et ses classes métier. La fenêtre graphique est un deuxième exécutable,
`manga_graphique.exe`, généré par compilation (il n'est pas fourni précompilé).

## 1. Préparer le dossier

Décompresser l'archive dans un dossier **ExtensionGraphique**, à côté de
Etape_12. Copier **Etape_12/mangas.json**, la version corrigée à 100 mangas,
dans ExtensionGraphique. Le json.hpp 3.11.3 est déjà joint (licence MIT).
Le catalogue de 2 mangas fictifs est un jeu de test séparé. Ne pas remplacer
le catalogue réel par ce fichier.

Depuis PowerShell à la racine du TP :
```powershell
Copy-Item .\Etape_12\mangas.json .\ExtensionGraphique\mangas.json
```

## 2. Dépendances Windows (MSYS2 UCRT64)

Ouvrir l'application **MSYS2 UCRT64** dans le menu Démarrer de Windows.
Si l'installation MSYS2 a besoin d'une mise à jour, effectuer `pacman -Syu`,
fermer et rouvrir le terminal si demandé, puis relancer la commande.
Installer GCC, CMake, Ninja, Qt 6 Widgets et Qt 6 Multimedia :
```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-multimedia
```
Ne pas mélanger UCRT64 et MINGW64. Toutes les bibliothèques et le compilateur
doivent être dans le même environnement. L'installation peut être volumineuse.

Sources : https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-qt6-base
et https://packages.msys2.org/base/mingw-w64-qt6-multimedia
(la version installée sera affichée par `pacman -Q`).

## 3. Compiler et lancer dans MSYS2 UCRT64

Se placer dans ExtensionGraphique (adapter le nom du dossier si nécessaire) :
```bash
cd "/c/Users/HP/Desktop/Tp Manga Manager/ExtensionGraphique"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target manga_graphique
./build/manga_graphique.exe
```
La fenêtre doit s'ouvrir. Lancer toujours depuis la racine ExtensionGraphique,
pour que le programme trouve mangas.json et les fichiers assets/.

Pour utiliser PowerShell ensuite :
```powershell
cd "$env:USERPROFILE\Desktop\Tp Manga Manager\ExtensionGraphique"
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
.\build\manga_graphique.exe
```
Les DLL Qt et plugins sont fournis par MSYS2 ; l'exécutable seul ne suffit pas
sur un autre PC sans déploiement des dépendances.

## 4. Interface et fonctions proposées

- Catalogue paginé et recherche de titre/ID sans distinction de casse.
- Tris titre, identifiant, chapitres, score et score puis titre, filtre de score,
  top 5.
- Sélection d'une ligne : couverture (si disponible), synopsis, informations
  détaillées, liste et fiches de personnages et médias du manga.
- Recherche globale des personnages avec contexte du manga.
- Formulaires de création/modification/suppression des mangas et personnages,
  champs enrichis, chemins de médias, validations, confirmation, JSON et .bak.
- Images et portraits locaux, galerie précédente/suivante.
- Vidéo intégrée et audio (lecture, pause, reprise, arrêt). Codecs nécessaires.
  Le volume global et les préférences de navigation sont mémorisés dans
  interface_graphique.ini. Le volume et l'activation permanents de la piste
  se modifient dans le formulaire Manga ; le panneau Médias permet les réglages
  temporaires. Les fichiers absents sont signalés, jamais téléchargés.
- F11 : plein écran ; Échap : mode fenêtré ; Ctrl+Q/menu Quitter : confirmation.
  La position de navigation peut être choisie en haut/bas/gauche/droite.
- Statistiques (mangas, personnages, score moyen, genres disponibles).
- Les classes métier et le mécanisme de sauvegarde transactionnelle de l'étape
  12 sont réutilisés : l'interface construit une copie, valide la sauvegarde,
  puis remplace le catalogue en mémoire seulement en cas de succès.

Aucune image ni musique commerciale n'a été ajoutée. Le catalogue corrigé
peut contenir des chemins manquants ou des informations inconnues ; ces champs
restent indiqués comme tels. Les médias de démonstration fictifs déjà utilisés
dans les étapes précédentes sont présents dans assets/.

## 5. Vérifier avant de modifier le vrai catalogue

Depuis UCRT64, dans ExtensionGraphique :
```bash
cp tests/mangas_test_etape12.json tests/mangas_travail_graphique.json
./build/manga_graphique.exe tests/mangas_travail_graphique.json
```
Vérifier : 2 mangas visibles ; sélectionner Les Archives du Vent ; consulter
la couverture, les personnages et les médias (lecture, pause, reprise, arrêt,
volume). Sélectionner Aurore : erreurs de média contrôlées. Tester ajout,
modification et suppression (manga et personnage), doublon, annulation,
fermeture/réouverture du même fichier de travail ; vérifier le fichier .bak.
Changer la disposition, tester F11/Échap, recherche, tris, statistiques.
Revenir ensuite au catalogue normal (lancer sans argument).

Test de démarrage facultatif après compilation :
```bash
./build/manga_graphique.exe tests/mangas_test_etape12.json --smoke-test
```

Test automatisé console (modèle métier partagé) :
```bash
cmake --build build --target manga_etape12
python tests/test_etape12.py build/manga_etape12.exe
```

Validation effectuée lors de la préparation : compilation de la cible console
avec GCC C++17, 12 scénarios automatisés réussis. La machine de préparation
ne dispose pas des en-têtes de développement Qt ni de CMake : la compilation
de l'interface graphique, les codecs et les interactions Windows restent à
tester sur votre ordinateur. Il faut garder le code et les captures véritables
des tests, ne pas présenter une maquette comme une application validée.

## 6. Extensions suivantes du guide

La présente archive commence le parcours graphique. Les défis indépendants
suivants ne sont pas encore intégrés : profils et favoris, suivi de lecture,
recommandations personnalisées, import API avec fonctionnement hors ligne et
musique d'ambiance indépendante de la piste du manga. Ils doivent être traités
et testés après validation de cette fenêtre. Les autres défis facultatifs déjà
réalisés (pagination, tri multicritères, recherche globale de personnages,
dispositions mémorisées, galerie et statistiques) sont inclus dans cette version.

## 7. Organisation

- InterfaceGraphique.h/.cpp : Widgets Qt et interactions.
- main_graphique.cpp : point d'entrée graphique.
- Bibliotheque, Manga, Personnage, JsonManager : logique métier existante.
- MediaService : vérification sécurisée des chemins relatifs.
- Application et InterfaceConsole : version console conservée.
- docs/Diagramme_UML_graphique.png et docs/Schema_graphique.png : schémas
  de cette extension ; anciens documents conservés pour l'étape 12.
