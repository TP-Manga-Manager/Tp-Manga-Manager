# Manga Manager — Etape 11 : Navigation et disposition

Cette archive est une version cumulative : elle contient aussi les fonctions
des etapes precedentes. Garder les anciens dossiers Etape1 a Etape_10.
Les README des etapes precedentes documentent leurs anciennes versions.

## Installation sous Windows (PowerShell, depuis VS Code)

Télécharger l'archive dans Téléchargements et fermer le programme précédent.
Exécuter les commandes ligne par ligne :

```powershell
cd "$env:USERPROFILE\Desktop\Tp Manga Manager"
Expand-Archive -LiteralPath "$env:USERPROFILE\Downloads\Etape11_corrigee.zip" -DestinationPath .\Etape_11
Copy-Item .\Etape_10\json.hpp .\Etape_11\json.hpp
Copy-Item .\Etape_10\mangas.json .\Etape_11\mangas.json
cd Etape_11
g++ -std=c++17 -Wall -Wextra main.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp Application.cpp MediaService.cpp AudioService.cpp ConsoleService.cpp InterfaceConsole.cpp -o manga_etape11.exe -lshell32 -lwinmm
.\manga_etape11.exe
```

Le fichier json.hpp et le catalogue mangas.json du groupe sont à reprendre
de l'étape précédente, pas à remplacer par les données fictives de test.
Adapter le nom du ZIP si Windows a ajouté (1) à son nom.
Ne pas compiler les fichiers de outils/ avec le main.cpp : ils contiennent
un autre point d'entrée.

Pour les tests ci-dessous, quitter d'abord le programme normal (0), puis :

```powershell
.\manga_etape11.exe tests/mangas_test_etape9.json
```

## Objectifs du guide
- InterfaceConsole sépare navigation et zone de contenu à l'accueil.
- Les résultats d'une opération occupent l'écran jusqu'à ce que l'utilisateur
  appuie sur Entrée ; le menu principal redevient alors accessible.
- ConsoleService efface uniquement l'affichage si le terminal le permet,
  jamais la collection en mémoire.
- Option 11 : horizontal haut/bas ou vertical gauche/droite.
- Les menus se replient sur plusieurs lignes ou reviennent à la disposition
  horizontale si le terminal est trop étroit (moins de 58 colonnes).
  La largeur est réévaluée à chaque accueil. Largeur pratique minimale : 24.
- Défi : mémoriser la disposition dans config.json, créé automatiquement
  dans le dossier de cette étape. Les données manga ne sont pas modifiées
  sur disque par ce réglage ; leur sauvegarde est prévue à l'étape 12.
- Les commandes d'affichage de l'étape 10 restent disponibles.

## Tests rapides
- 11, puis 3, puis Entrée : menu vertical à gauche.
- 11, puis 4, puis Entrée : menu vertical à droite.
- 11, puis 2, puis Entrée : menu horizontal en bas.
- 11, puis 1, puis Entrée : menu horizontal en haut.
- 9, puis Nara : deux résultats ; Entrée pour revenir.
- Redimensionner le terminal et revenir au menu : vérifier le repli.
- Choisir une disposition, quitter avec 0, relancer : disposition mémorisée.
- Une modification du catalogue reste en mémoire après un changement
  de disposition. Elle n'est pas encore persistante.

Le menu est facilement accessible après chaque opération ; il ne reste
pas simultanément à côté des résultats détaillés (console simple).

## Vérification et limites
Compilation C++17 et scénarios console testés sous Linux. Les fonctions
audio, vidéo et plein écran propres à Windows restent à vérifier sur le PC.
Les ressources de démonstration des étapes 7 et 8 sont conservées sans
modification ; aucun nouveau média commercial n'a été ajouté.
