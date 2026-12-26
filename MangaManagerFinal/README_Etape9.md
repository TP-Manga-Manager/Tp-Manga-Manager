# Manga Manager — Etape 9 : Personnages

Cette archive est une version cumulative : elle contient aussi les fonctions
des etapes precedentes. Garder les anciens dossiers Etape1 a Etape8.
Les README des etapes precedentes documentent leurs anciennes versions.

## Installation sous Windows (PowerShell, depuis VS Code)

Télécharger l'archive dans Téléchargements et fermer le programme précédent.
Exécuter les commandes ligne par ligne :

```powershell
cd "$env:USERPROFILE\Desktop\Tp Manga Manager"
Expand-Archive -LiteralPath "$env:USERPROFILE\Downloads\Etape9_corrigee.zip" -DestinationPath .\Etape9
Copy-Item .\Etape8\json.hpp .\Etape9\json.hpp
Copy-Item .\Etape8\mangas.json .\Etape9\mangas.json
cd Etape9
g++ -std=c++17 -Wall -Wextra main.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp Application.cpp MediaService.cpp AudioService.cpp -o manga_etape9.exe -lshell32 -lwinmm
.\manga_etape9.exe
```

Le fichier json.hpp et le catalogue mangas.json du groupe sont à reprendre
de l'étape précédente, pas à remplacer par les données fictives de test.
Adapter le nom du ZIP si Windows a ajouté (1) à son nom.
Ne pas compiler les fichiers de outils/ avec le main.cpp : ils contiennent
un autre point d'entrée.

Pour les tests ci-dessous, quitter d'abord le programme normal (0), puis :

```powershell
.\manga_etape9.exe tests/mangas_test_etape9.json
```

## Objectifs du guide
- Personnage.h et Personnage.cpp : identifiant, nom, âge et taille optionnels,
  rôle, description, capacités, chemin d'image.
- Manga contient un vector<Personnage> : composition, relation un-à-plusieurs.
- Bibliotheque lit le tableau JSON characters, tolère les champs manquants,
  ignore les identifiants invalides ou dupliqués dans un même manga.
- Fiche détaillée, sélection du personnage par ID et recherche globale
  (défi du guide). Aucune donnée inconnue n'est inventée.
- Les portraits peuvent être ouverts si un fichier autorisé est renseigné.
  Le jeu de tests ne contient pas de portraits.

## Tests rapides
- 5, puis 101, puis 4 : liste des deux personnages Nara (1) et Tilo (2).
- 1 : fiche de Nara, âge et taille inconnus.
- 2 : fiche de Tilo, âge 20 ans, taille 168 cm.
- 999 : personnage introuvable, sans fermeture du programme.
- 0 puis 0 : retour au menu principal.
- 9, puis Nara : deux résultats, dans deux mangas différents.
- 0 : quitter.

Les titres et personnages du fichier de test sont fictifs. Les personnages
réels présents dans mangas.json sont lus sans ajouter de données inventées.
Le catalogue du groupe peut ne pas contenir d'informations pour chaque manga.

## Vérification et limites
Compilation C++17 et scénarios console testés sous Linux. Les fonctions
audio, vidéo et plein écran propres à Windows restent à vérifier sur le PC.
Les ressources de démonstration des étapes 7 et 8 sont conservées sans
modification ; aucun nouveau média commercial n'a été ajouté.
