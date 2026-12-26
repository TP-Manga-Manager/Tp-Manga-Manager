# Étape 1 — Analyse et correction du programme initial

Le programme lit le fichier `mangas.json` sans bibliothèque JSON externe, repère le tableau `data`, extrait les champs de chaque objet, traite les erreurs de conversion, stocke les mangas dans un vecteur puis les trie par identifiant croissant avant l'affichage.

## Schéma de fonctionnement original

![Schéma de flux original de l'étape 1 : fichier, lecture, extraction, stockage, tri et affichage](Schema_flux_Etape1.webp)

Ce schéma correspond au code de cette étape. Les captures de compilation et d'exécution sont également conservées dans ce dossier.

## Compilation et exécution (MSYS2 UCRT64)

Depuis ce dossier, exécuter :

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o manga.exe
./manga.exe
```

Le fichier de données doit être dans le répertoire courant. Les valeurs de chapitres inconnues sont affichées avec un point d'interrogation.
