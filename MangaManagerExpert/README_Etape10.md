# Manga Manager — Etape 10 : Plein écran et raccourcis

Cette archive est une version cumulative : elle contient aussi les fonctions
des etapes precedentes. Garder les anciens dossiers Etape1 a Etape9.
Les README des etapes precedentes documentent leurs anciennes versions.

## Installation sous Windows (PowerShell, depuis VS Code)

Télécharger l'archive dans Téléchargements et fermer le programme précédent.
Exécuter les commandes ligne par ligne :

```powershell
cd "$env:USERPROFILE\Desktop\Tp Manga Manager"
Expand-Archive -LiteralPath "$env:USERPROFILE\Downloads\Etape10_corrigee.zip" -DestinationPath .\Etape_10
Copy-Item .\Etape9\json.hpp .\Etape_10\json.hpp
Copy-Item .\Etape9\mangas.json .\Etape_10\mangas.json
cd Etape_10
g++ -std=c++17 -Wall -Wextra main.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp Application.cpp MediaService.cpp AudioService.cpp ConsoleService.cpp -o manga_etape10.exe -lshell32 -lwinmm
.\manga_etape10.exe
```

Le fichier json.hpp et le catalogue mangas.json du groupe sont à reprendre
de l'étape précédente, pas à remplacer par les données fictives de test.
Adapter le nom du ZIP si Windows a ajouté (1) à son nom.
Ne pas compiler les fichiers de outils/ avec le main.cpp : ils contiennent
un autre point d'entrée.

Pour les tests ci-dessous, quitter d'abord le programme normal (0), puis :

```powershell
.\manga_etape10.exe tests/mangas_test_etape9.json
```

## Objectifs du guide
Nous conservons le parcours console (pas de GUI). Le guide autorise
explicitement une documentation des limites du plein écran dans ce parcours.
- ConsoleService : mesure des dimensions du terminal, tentative de bascule
  via l'API console Windows si elle est disponible, sinon aide explicite.
- Option 10 : dimensions et commandes d'affichage.
- Au menu principal, saisir f11 ou esc puis Entrée lance les commandes
  console. Saisir q puis Entrée demande une confirmation pour quitter.
- Le F11 physique est une commande de VS Code : il agrandit la fenêtre
  hôte sans réinitialiser le catalogue. Appuyer de nouveau sur F11 pour
  revenir. Échap physique ne peut pas garantir la sortie du plein écran
  dans VS Code.
- La largeur est recalculée à l'affichage suivant du menu. La disposition
  adaptative complète est réalisée à l'étape 11.

## Tests rapides
- 10, puis 3 : les dimensions sont affichées.
- 1 : bascule si disponible ; sinon message d'aide honnête.
- 2 : tentative de retour au mode fenêtre.
- 0 : retour au menu principal.
- Appuyer physiquement sur F11 dans VS Code, puis encore F11.
- 9 puis Nara : vérifier que le catalogue est toujours accessible.
- Saisir q puis Entrée, choisir 0 : annuler la fermeture.
- Saisir q puis Entrée, choisir 1 : quitter.

Le programme ne capte pas les événements clavier de la fenêtre VS Code.
La branche Windows native et le plein écran physique sont à tester sur PC.

## Vérification et limites
Compilation C++17 et scénarios console testés sous Linux. Les fonctions
audio, vidéo et plein écran propres à Windows restent à vérifier sur le PC.
Les ressources de démonstration des étapes 7 et 8 sont conservées sans
modification ; aucun nouveau média commercial n'a été ajouté.
