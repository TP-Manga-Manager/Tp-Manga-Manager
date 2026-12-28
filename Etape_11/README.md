# Manga Manager · Étape 11 · La disposition du menu

Version console en C++17. Ce dossier est autonome. Conserver ensemble les sources, les fichiers JSON et le dossier `assets`.

## Lancement

Sous Windows avec GCC dans MSYS2 UCRT64, ouvrir **Lancer.bat**. Le script se place dans le bon dossier, active UTF-8 et compile le programme. Pour exécuter une version déjà compilée, ouvrir PowerShell dans `Etape_11` et saisir `.\manga_etape11.exe`.

Sous Linux, depuis ce dossier, utiliser `g++ -std=c++17 -Wall -Wextra *.cpp -o manga_etape11` puis `./manga_etape11`. CMake est aussi disponible avec `cmake -S . -B build` puis `cmake --build build`. Lancer le binaire depuis le dossier qui contient mangas.json.

## Parcours de vérification

- **1 à 4** affichent la collection, recherchent par titre, alias, auteur, genre ou ID, présentent le top 5 et proposent les tris. **7** filtre les scores et **8** permet de recharger.
- **5 → 2 → 4 → 2** affiche le manga Berserk, sa liste de personnages puis la fiche de Casca. Entrer 0 pour remonter d’un niveau. **9** puis `casca` retrouve aussi le manga par le nom du personnage.
- **5 → 2** puis **1**, **2** ou **3** donne accès à la couverture, au clip ou au son du manga. **12** ouvre la galerie, **13** contrôle l’ambiance et **14** charge un exemple fictif distinct des 100 titres.

Le terminal affiche du texte. Les PNG et MP4 s’ouvrent dans les logiciels associés au système. Un chemin manquant ou refusé laisse le menu accessible. Les 100 couvertures alternatives et les clips de présentation ont été créés pour le TP. Ce ne sont pas des affiches ou bandes-annonces officielles. Les mangas partagent une piste musicale. Un second lecteur gère l’ambiance. La lecture MP3 intégrée utilise MCI sous Windows. Ailleurs les commandes restent accessibles avec un message d’indisponibilité.

## Personnages

Chaque Manga possède un `vector<Personnage>` qui regroupe les fiches de son tableau JSON `characters`. Cette composition lie la durée de vie des personnages à celle du manga et évite de synchroniser plusieurs tableaux. Une association simple permettrait aux objets de vivre indépendamment. Le couple identifiant du manga et identifiant local distingue les homonymes. Les valeurs numériques absentes sont représentées par `null` et `std::optional`.

Le catalogue livré contient 104 fiches pour 100 titres. Berserk, One Piece, Fullmetal Alchemist et Naruto proposent deux personnages chacun. Les descriptions sont des résumés pédagogiques. Les 104 portraits fournis par l’équipe sont intégrés. 52 âges et 51 tailles sont documentés ; les autres valeurs restent non renseignées. Les références figurent dans assets/sources_personnages.json. Le champ `image` accepte le chemin relatif d’un portrait autorisé. Le jeu de test de l’étape 9 inclut un âge et une taille connus, des valeurs absentes et un doublon. Voir [le dictionnaire des données](CATALOGUE.md) pour les deux titres dont l’identification est provisoire.

## Affichage console

Taper **f11**, **esc** ou **q** puis Entrée au menu principal. Le menu **10 → 3** indique les dimensions. La commande q demande confirmation. Le catalogue reste chargé pendant le changement de mode.

Une touche physique produit un événement clavier reçu par le logiciel qui a le focus. Ici la boucle lit des commandes ligne par ligne. Le plein écran occupe l’écran alors que le mode fenêtré laisse une fenêtre redimensionnable. La console Windows tente le changement si son hôte l’autorise. Sinon, suivre l’aide affichée. Dans VS Code, F11 agit généralement sur la fenêtre de l’éditeur. Le terminal contrôle ses propres raccourcis.

## Navigation

**11** puis **1**, **2**, **3** ou **4** place le menu en haut, en bas, à gauche ou à droite. Le programme relit la préférence dans `config.json`. Redimensionner le terminal puis revenir au menu pour recalculer les colonnes. En dessous de 58 colonnes, un menu latéral se replie horizontalement. Entrée ramène à l’accueil après une opération.

Cette interface textuelle (TUI) sépare la navigation du contenu. Effacer l’affichage laisse les objets en mémoire. Une interface graphique (GUI) utiliserait des composants de fenêtre. Une bibliothèque comme FTXUI peut automatiser la mise en page et les événements. Ici les calculs sont dans InterfaceConsole.

Le menu **6** modifie la collection en mémoire pour la session. Quitter ou recharger annule ces modifications.

## Tests reproductibles

Dans PowerShell avec Python 3, exécuter ces commandes depuis le dossier de l’étape après compilation. Le premier script attend le catalogue livré avant toute modification. Le test audio utilise le périphérique Windows.

```powershell
python tests/verifier.py .\manga_etape11.exe
python tests/audio.py .\manga_etape11.exe
```
