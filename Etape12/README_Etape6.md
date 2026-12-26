# Manga Manager — Etape 6

Adaptation de la base Etape5 du groupe, suivant le modele enrichi observe
dans le depot de la camarade et le guide du TP (etape 6). Ce dossier n'est
pas une copie integrale de sa version finale.

## Installation dans le projet Windows

1. Dans VS Code, copier le dossier Etape5 et renommer la copie Etape6.
2. Supprimer de cette copie seulement les anciens executables et captures
   si vous le souhaitez. Garder **json.hpp** (nlohmann/json) et **mangas.json**.
3. Copier les sept fichiers .h/.cpp de cette archive dans Etape6 et accepter
   leur remplacement. Copier egalement les dossiers outils et tests ainsi que
   ce README. Ne pas remplacer le fichier de donnees original.
4. Ouvrir un terminal PowerShell dans VS Code, dans le dossier Etape6.

Compilation de l'application :

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Manga.cpp Bibliotheque.cpp Application.cpp -o manga_etape6.exe
.\manga_etape6.exe
```

La version d'origine du JSON doit encore fonctionner. Saisir 5, puis un ID
existant (par exemple 2 si Berserk est present). Les nouvelles informations
seront indiquees comme non renseignees si elles manquent. Saisir 0 pour quitter.

## Enrichissement du fichier de donnees

Cet outil est un programme distinct, a compiler separement. Il ne faut
pas l'ajouter a la compilation de Manga Manager (il a son propre main).

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -I. outils/enrichir_json.cpp -o enrichir_json.exe
.\enrichir_json.exe
.\manga_etape6.exe mangas_enrichis.json
```

L'outil ajoute les champs manquants a tous les enregistrements et conserve
les donnees existantes. Il cree mangas_enrichis.json sans ecraser mangas.json.
Il refuse d'ecraser une copie enrichie existante. Lancez le choix 5 > ID 2 :
les informations de Berserk presentes dans les exemples du guide sont
renseignees (auteur, genres, statut et personnage). Il s'agit de donnees
pedagogiques issues du guide, a verifier/actualiser si necessaire.

Pour le vrai catalogue, completer progressivement les champs a partir de
sources autorisees ou de donnees fournies par le groupe. Ne pas inventer
de synopsis, de date, de mesure ou de chemin. Ne pas inclure de ressources
multimedia pour lesquelles vous n'avez pas d'autorisation. Le test fictif
fourni montre un exemple de fiche enrichie. Le chemin de couverture de cet
exemple n'a volontairement pas de fichier associe.

Apres validation seulement, renommer dans Etape6 le fichier mangas.json en
mangas_initial.json, puis mangas_enrichis.json en mangas.json. Cela permet
a l'application d'utiliser la nouvelle version au demarrage sans argument.
Ne pas renommer de fichier dans Etape5.

## Structure JSON documentee

| Cle | Type | Regle |
|---|---|---|
| data | tableau | obligatoire a la racine |
| mal_id | entier | obligatoire, strictement positif, unique |
| title | chaine | obligatoire, non vide |
| chapters | entier ou null | facultatif, >= 0 ; null = inconnu |
| score | nombre ou null | facultatif, 0 a 10 ; null = inconnu |
| original_title | chaine ou null | facultatif ; title_japanese accepte |
| alternative_titles | tableau de chaines | facultatif ; title_synonyms accepte |
| author | chaine ou null | facultatif ; authors accepte |
| date | chaine ou null | facultatif ; publication_date accepte |
| status | chaine ou null | facultatif |
| synopsis | chaine ou null | facultatif ; provenance autorisee |
| genres | tableau | chaines ou objets avec name |
| media | objet | facultatif, chemins relatifs |
| media.cover | chaine ou null | chemin de l'image, sans lecture a l'etape 6 |
| media.trailer | chaine ou null | chemin de video |
| media.audio | chaine, objet ou null | chemin ou objet file/enabled/volume |
| characters | tableau d'objets | facultatif |
| characters[].id | entier positif | unique dans le manga |
| characters[].name | chaine | nom obligatoire pour conserver le personnage |
| characters[].age / height | entier / nombre ou null | facultatifs ; taille en cm |
| characters[].role / description / image | chaine ou null | facultatifs |
| characters[].abilities | tableau de chaines | facultatif |

Le score et le nombre de chapitres sont des optional ; une vraie valeur 0
est conservee. Les chapitres et scores inconnus sont places en fin de tri,
et les notes inconnues n'entrent pas dans le Top 5 ni le filtrage de notes.
Les valeurs facultatives incorrectes deviennent inconnues, les mangas
sans identifiant ou titre valide et les doublons sont ignores.
Les chemins media sont stockes, sans ouverture ni lecture multimedia.
Les personnages sont lus et listes ; leur classe et gestion complete
appartiennent a l'etape 9.

## Tests manuels

```powershell
.\manga_etape6.exe tests/mangas_test_etape6.json
```

- Attendu : 5 mangas charges et 2 ignores.
- 5 puis 101 : fiche avec auteur, genre, synopsis et deux personnages.
- 5 puis 104 : score inconnu, champs enrichis absents sans erreur.
- 4 puis 3 : chapitres nuls/inconnus en fin de liste, 0 reste connu.
- 3 : trois mangas notes (deux a 9.2 et un a 0).
- 7 puis 9 : deux resultats, tri alphabetique a egalite.
- 0 : quitter.

```powershell
.\manga_etape6.exe tests/mangas_ancien_format.json
.\manga_etape6.exe tests/json_invalide.json
.\manga_etape6.exe fichier_absent.json
```

Le premier charge trois anciens enregistrements. Les deux autres affichent
une erreur claire. Ne pas copier de fichier test sous le nom mangas.json.

## Outils et bibliotheques

C++17, g++, STL (vector, optional, string, algorithm, set, filesystem,
fstream, iomanip, sstream), nlohmann/json (single-header).
La compilation de verification de cette archive a utilise json.hpp v3.11.3 ;
pour votre rendu, noter aussi la version reelle de votre propre json.hpp
(macro NLOHMANN_JSON_VERSION_MAJOR/MINOR/PATCH).
Pas de bibliotheque audio/graphique requise pour l'etape 6.

Les fonctions de gestion de l'Etape5 modifient la collection uniquement en
memoire. La sauvegarde permanente de l'application sera implementee a
l'etape 12 : ne pas l'annoncer comme terminee.
