# Manga Manager — Étape 12 : CRUD et sauvegarde

Version cumulative du projet C++17, en mode console. Les fonctionnalités
des étapes précédentes sont conservées. Le catalogue réel du groupe reste
celui de l'étape 11 (100 mangas après correction de l'identifiant dupliqué).
Les anciens README documentent les versions historiques.

## 1. Installer et compiler sous Windows (VS Code, terminal PowerShell)

Terminer l'étape 11 et fermer le programme. Télécharger le ZIP dans
Téléchargements, puis exécuter :

```powershell
cd "$env:USERPROFILE\Desktop\Tp Manga Manager"
Expand-Archive "$env:USERPROFILE\Downloads\Etape12_corrigee.zip" -DestinationPath Etape_12
Copy-Item .\Etape_11\json.hpp .\Etape_12
Copy-Item .\Etape_11\mangas.json .\Etape_12
cd Etape_12
g++ -std=c++17 -Wall -Wextra main.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp Application.cpp MediaService.cpp AudioService.cpp ConsoleService.cpp InterfaceConsole.cpp JsonManager.cpp -o manga_etape12.exe -lshell32 -lwinmm
.\manga_etape12.exe
```

Le ZIP ne contient ni le catalogue réel, ni le fichier json.hpp : il faut
les copier depuis l'étape 11 comme ci-dessus. Si le nom du ZIP téléchargé
comporte un suffixe (1), adapter son nom dans la commande. Ne pas lancer
`g++ *.cpp` depuis le dossier principal : chaque étape est indépendante.

Prérequis : VS Code, GCC / MinGW-w64 avec C++17, nlohmann/json (fichier
json.hpp, tests locaux effectués avec la version 3.11.3), bibliothèques
Windows shell32 et winmm. L'image et la vidéo sont ouvertes par le logiciel
associé au type de fichier. L'audio natif emploie MCI. Sur Linux, le code
console compile sans shell32 / winmm ; les fonctions natives de lecture
audio Windows ne sont pas disponibles.

CMakeLists.txt est également fourni comme alternative. Les commandes g++
ci-dessus sont la méthode de compilation utilisée pour le TP.
Python 3 est facultatif (uniquement pour les tests automatiques).

## 2. Fonctionnalités de l'étape 12

Dans le menu principal, sélectionner **6. Gestion** :
1. Ajouter un manga (ID, titre, chapitres, score).
2. Modifier un manga (ID stable, titre, chapitres, score).
3. Supprimer un manga, avec confirmation et suppression de ses personnages.
4. Gérer les personnages d'un manga : ajouter, modifier, supprimer, consulter.
5. Modifier les informations complémentaires et les chemins des médias.

Les ID des mangas sont positifs et uniques dans la bibliothèque. L'ID d'un
personnage est positif et unique dans son manga : deux mangas différents
peuvent avoir chacun un personnage avec l'ID 1. Les champs facultatifs restent
inconnus si aucune valeur n'est fournie. Les noms et titres ne peuvent pas
être vides. Les identifiants ne sont pas modifiables par le CRUD.

Les ajouts et modifications du modèle sont immédiatement sauvegardés après
validation : pas besoin d'une action de sauvegarde supplémentaire. Aucune
opération CRUD ne modifie les dossiers des étapes précédentes.

## 3. Mécanisme de sauvegarde

Application crée une copie de la bibliothèque et effectue l'opération dans
cette copie. Bibliotheque convertit la collection en JSON, conserve les clés
supplémentaires des enregistrements valides, puis appelle JsonManager.

JsonManager vérifie que le fichier correspond à la source chargée, écrit un
temporaire dans le même système de fichiers, ferme le flux, relit et vérifie
le JSON. Il prépare une copie de secours `mangas.json.bak`, puis remplace
le fichier principal sans le supprimer au préalable (MoveFileExW sous
Windows ou rename sous Linux). Si une opération échoue, l'ancienne
collection reste en mémoire et le fichier principal n'est pas remplacé.
La copie de secours correspond à la version immédiatement précédente.
Cette méthode ne garantit pas la résistance à toutes les coupures
d'alimentation ni à des modifications simultanées par deux programmes :
utiliser une seule instance à la fois.

Un fichier JSON valide mais comportant des enregistrements ignorés (ID
dupliqués, objet personnage mal formé, etc.) peut être consulté ; les
sauvegardes sont bloquées pour éviter de faire disparaître ces données.
Corriger le fichier puis utiliser 8 > 2 pour recharger, ou relancer
l'application. Les valeurs facultatives invalides sont normalisées en null.

Le défi de mémorisation de la position du menu est conservé (config.json).
Les contrôles audio interactifs restent des réglages de session, comme dans
l'étape 8. Les réglages de piste déjà contenus dans le JSON sont conservés.

## 4. Tests manuels : ne pas modifier le vrai catalogue

Quitter le catalogue réel avec 0 puis créer une copie de travail du jeu
fictif propre :

```powershell
Copy-Item .\tests\mangas_test_etape12.json .\tests\mangas_travail_etape12.json
.\manga_etape12.exe tests/mangas_travail_etape12.json
```

Le programme écrit toujours dans le fichier donné en argument. Le jeu
fictif contient deux mangas valides : IDs 101 et 102.

### Test A — Ajout, persistance et modification d'un manga

1. Au menu principal : 6, puis 1.
2. ID : 9001 ; titre : Manga test ; chapitres : 12 ; score : 8.5.
3. Vérifier « Manga ajoute et sauvegarde », puis Entrée pour revenir.
4. Quitter avec 0. Relancer **le même fichier** :

```powershell
.\manga_etape12.exe tests/mangas_travail_etape12.json
```

5. Vérifier 3 mangas chargés. Au menu : 5, puis 9001, puis 0 et Entrée.
6. Modifier : 6, puis 2, puis 9001, puis le nouveau titre « Manga modifie »,
   20 chapitres, score 9. Entrée pour revenir.
7. Vérifier que l'ajout du même ID est refusé (6, 1, 9001).

### Test B — CRUD personnage

1. 6, puis 4, puis 9001 : gestion des personnages de Manga modifie.
2. 1 puis ID 1. Remplir : nom Lina ; âge -1 ; taille -1 ;
   rôle Archiviste ; description Fiche de test ; capacités Lecture ;
   image vide (Entrée).
3. Vérifier « Personnage ajoute et sauvegarde ».
4. Choisir 2 puis ID 1 pour modifier. Nom Lina modifiee, âge 20, taille 168.
   Appuyer sur Entrée dans les quatre champs restants pour conserver leurs
   anciennes valeurs (rôle, description, capacités, image).
5. 0 puis Entrée : revenir au menu principal. Quitter et relancer le même
   fichier ; 9 puis Lina doit donner un résultat modifié.
6. 6 puis 4 puis 9001 puis 3 puis 1 : demander la suppression du personnage.
   Tester 0 pour annuler ; refaire 3, 1, 1 pour confirmer.
7. 0 puis Entrée : menu principal. 6, 3, 9001, 0 : annuler la suppression
   du manga ; refaire 6, 3, 9001, 1 après retour au menu pour confirmer.
   Redémarrer : 2 mangas chargés.

### Test C — Sauvegarde de secours

Après chaque CRUD réussi, observer dans tests/ le fichier
mangas_travail_etape12.json.bak. Il contient exactement les données
d'avant la dernière modification réussie.

Pour restaurer volontairement cette version de test, fermer le programme,
sauvegarder d'abord le fichier actuel sous un autre nom, vérifier que la
copie de secours est bien celle souhaitée, puis restaurer :

```powershell
Copy-Item .\tests\mangas_travail_etape12.json .\tests\avant_restauration.json
Copy-Item .\tests\mangas_travail_etape12.json.bak .\tests\mangas_travail_etape12.json
.\manga_etape12.exe tests/mangas_travail_etape12.json
```

Pour le vrai catalogue, appliquer la même procédure à mangas.json et
mangas.json.bak **uniquement après avoir vérifié leur contenu**. Ne jamais
écraser la seule copie valide. En cas de permission refusée ou d'espace
disque insuffisant, corriger le problème puis réessayer l'opération.

## 5. Tests de robustesse et régression

Le script suivant utilise un répertoire temporaire et ne touche pas au
catalogue du groupe (Python 3 facultatif) :

```powershell
python tests/test_etape12.py .\manga_etape12.exe
```

Les 12 scénarios automatiques ont été exécutés sous Linux : ajout, édition,
unicité, rechargement, suppression et annulations pour mangas et personnages,
conservation de clés supplémentaires, échec d'écriture sans modification
du catalogue, refus de sauvegarde en présence de doublons, récupération.
Le test d'échec bloque le remplacement de .bak par un dossier avec témoin.
Compilation et tests des API Windows MCI, ShellExecute et MoveFileEx ainsi
que F11 physique restent à vérifier sur le PC Windows du groupe.

Autres fichiers de test fournis :
- Fichier absent : lancer avec un chemin inexistant, sans le créer.
- tests/json_invalide.json : erreur JSON.
- tests/mangas_test_etape6.json et tests/mangas_test_etape9.json : scores
  inconnus, ID dupliqués, données invalides et champs facultatifs.
- tests/mangas_test_etape7.json, tests/mangas_test_etape8.json : chemins
  de médias absents ou non autorisés. Le jeu de test de l'étape 9 est
  volontairement invalide pour la sauvegarde ; utiliser celui de l'étape 12
  pour les CRUD.

## 6. Architecture et travail final

- Manga / Personnage : objets métier et relations de composition.
- Bibliotheque : collection, recherche, tri, conversion et lecture JSON.
- JsonManager : sauvegarde avec fichier temporaire et secours.
- Application : saisies, contrôle des opérations et navigation.
- MediaService / AudioService : ouverture des fichiers et contrôle du son.
- ConsoleService / InterfaceConsole : affichage terminal et disposition.
- docs/Diagramme_UML.png : diagramme de classes actualisé (vue synthétique).
- docs/Schema_fonctionnement.png : flux de l'application, dont sauvegarde.
  Les fichiers .dot correspondants permettent de modifier les diagrammes.

Avant le rendu : compiler et tester sous Windows, ajouter les captures
réelles choisies avec le professeur, vérifier le catalogue définitif et
les ressources, préciser les versions locales avec `g++ --version` et
compléter les contributions des membres du groupe. Ne pas présenter les
données et médias fictifs de démonstration comme des ressources officielles.
Chaque membre doit savoir expliquer le code et le mécanisme de sauvegarde.

Cette version est une application console, pas une GUI avec lecteur intégré.
Le plein écran dépend du terminal. Les quatre dispositions sont affichées à
l'accueil ; la navigation revient par Entrée après une opération.
