# Manga Manager • Étape 6 — Fiches détaillées

## Découvrir le résultat

Extraire le ZIP entier. 

Sous Windows, lancer **Lancer.bat** depuis le dossier extrait. Le script utilise g++ depuis MSYS2 UCRT64 dans C:\msys64 ou depuis le PATH. Il compile les quatre fichiers C++ et ouvre le menu. Le dépôt GitHub et les fichiers des autres étapes restent indépendants.

Dans le terminal MSYS2 UCRT64 ouvert dans Etape6, la commande équivalente est

    g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Application.cpp Bibliotheque.cpp Manga.cpp -o manga_etape6.exe
    ./manga_etape6.exe

Sous Linux ou macOS, remplacer manga_etape6.exe par manga_etape6. Utiliser un terminal UTF-8. Si les titres japonais apparaissent sous forme de carrés, vérifier que la police prend en charge les caractères japonais. La bibliothèque nlohmann/json 3.11.3 est incluse dans json.hpp. Aucun accès réseau ni Qt requis.

## Démonstration du binôme

1. Vérifier le message « 100 mangas charges, 0 ignores ».
2. Saisir 5 puis 13 pour afficher One Piece. Comparer la fiche avec l’objet de même ID dans mangas.json. Les chapitres inconnus restent distincts de zéro.
3. Saisir 2 puis 1 puis Urasawa. La recherche consulte le titre, le titre original, les alias, les auteurs et les genres. Essayer ensuite Aventure puis Demon Slayer. Une fiche trouvée dans plusieurs champs n’apparaît qu’une fois. La recherche console ignore la casse ASCII et conserve les accents.
4. Saisir 5 puis 144267 pour vérifier la fiche qui partageait son identifiant avec Spy x Family. Essayer ensuite 119161.
5. Quitter avec 0. Les modifications du menu de gestion restent en mémoire pour cette étape. La sauvegarde persistante relève de l’étape 12.

## Architecture à expliquer

1. main.cpp utilise mangas.json par défaut ou le chemin fourni en argument.
2. Bibliotheque::charger ouvre le fichier et vérifie la présence de data. Il construit un vector temporaire. Un fichier illisible ou un JSON invalide ne remplace pas la collection existante.
3. Pour chaque élément, le chargeur contrôle l’ID et le titre. Il convertit les nombres avec optional et extrait les tableaux, les objets imbriqués et les textes. Les champs manquants ne provoquent pas d’arrêt.
4. Manga regroupe les informations, un objet Media et un vector de structures Personnage. Ses accesseurs const permettent la recherche sans modifier les données. La gestion complète des personnages viendra à l’étape 9.
5. Application demande l’ID, recherche le manga, traite une absence puis appelle afficherFicheComplete. Tous les synopsis viennent du JSON.

## Champs JSON

| Champ | Type et règle |
|---|---|
| data | Tableau obligatoire à la racine |
| mal_id | Entier positif unique obligatoire. Une deuxième occurrence est ignorée |
| title | Chaîne obligatoire contenant du texte |
| chapters | Entier positif ou nul, null si inconnu |
| score | Nombre de 0 à 10 ou null |
| original_title | Titre dans la langue originale, chaîne facultative |
| alternative_titles | Tableau de titres localisés ou romanisés |
| author | Chaîne, avec plusieurs créateurs si nécessaire |
| date | Année de première publication de la version décrite, sous forme de texte |
| status | Statut connu ou null. Les statuts décrivent la série originale, sans garantie de publication cette semaine |
| synopsis | Court résumé original en français ou null |
| genres | Tableau de catégories éditoriales en français |
| media | Objet avec cover et trailer, chemins relatifs ou null |
| media.audio | Objet contenant file, enabled et volume de 0 à 100 |
| characters | Tableau d’objets avec id local et name, puis role, age, height, description, abilities et image facultatifs |

En dehors de data, mal_id et title, les champs peuvent manquer. Une liste vide signifie qu’aucune valeur n’est renseignée. Un nombre inconnu reste null. Le chargeur accepte aussi title_japanese, title_synonyms, authors, publication_date, published.from et un chemin audio simple. Exemple minimal compatible dans tests/mangas_ancien_format.json. Exemple imbriqué dans tests/mangas_test_etape6.json, ID 101.

## Périmètre et vérifications

Les 100 titres, notes et nombres de chapitres proviennent du TP. Le fichier tests/catalogue_initial.json garde la version de départ, doublon compris. L’ID 144267 vient du catalogue MangaManagerFinal du groupe. Les autres ID sont des clés héritées du TP dont la correspondance externe n’est pas garantie.

100 fiches, dont deux provisoires, contiennent titre original, auteur, année, genres, personnage et synopsis. 87 ont un alias ou une transcription. Les 100 statuts comprennent deux identifications conditionnelles et une interruption datée à vérifier. Les notices sont rédigées pour le travail pédagogique, sans vérification bibliographique exhaustive. Les genres sont des choix de classement. Certaines séries ont plusieurs versions. Solo Leveling décrit le webtoon et Monogatari le premier cycle de romans. Le titre fourni Ketika est conservé, sa notice suit le titre entre parenthèses.

## Deux identifications provisoires

Menu 5 puis 117195 pour Wind Breaker. Le titre correspond ici par choix au manga japonais de Satoru Nii. Le titre seul ne permet pas de distinguer cette série du webtoon coréen. Référence de l’édition retenue https://prhcomics.com/book/?isbn=9781646518357

Menu 5 puis 107237 pour 20th Century Boys: Uchuujin. Les 16 chapitres du TP concordent avec la suite 21st Century Boys. Le sous-titre ne permet pas de confirmer ce rapprochement. Référence de la suite https://en.wikipedia.org/wiki/List_of_20th_Century_Boys_chapters

Tous les champs ajoutés à ces deux fiches décrivent des hypothèses de travail. Faire confirmer ces choix avant de les présenter comme définitifs. Titres, identifiants, scores et chapitres du TP sont conservés pour ces deux entrées.

Repères consultés pour les ambiguïtés et sources du projet

- https://github.com/TP-Manga-Manager/Tp-Manga-Manager/tree/main/Etape6
- https://github.com/TP-Manga-Manager/Tp-Manga-Manager/blob/main/MangaManagerFinal/mangas.json
- Guide étudiant du TP, pages 9 à 11
- https://kodansha.us/series/monogatari/
- https://kodansha.us/series/wind-breaker/
- https://en.wikipedia.org/wiki/Wind_Breaker_%28manhwa%29
- https://www.manga-news.com/index.php/actus/2012/05/14/Le-Spin-Off-de-20th-Century-Boys-chez-Panini

## Tests reproductibles

Après compilation sous Windows avec Python 3 installé, exécuter

    python tests/verifier.py ./manga_etape6.exe

Sous Linux, utiliser python3 tests/verifier.py ./manga_etape6. Le script lance les 100 fiches, interroge plusieurs champs et vérifie les petits catalogues. Il ne réécrit aucun fichier.

| Essai manuel | Résultat attendu |
|---|---|
| ./manga_etape6.exe tests/mangas_ancien_format.json | Trois fiches chargées malgré les champs absents |
| ./manga_etape6.exe tests/mangas_test_etape6.json | Cinq fiches valides, deux rejetées |
| Fiche 101 du jeu de test | Deux personnages et un chemin image |
| Fiches 103 et 105 du jeu de test | Valeurs zéro conservées, valeurs invalides inconnues |
| ./manga_etape6.exe tests/json_invalide.json | Erreur de lecture contrôlée |
| ./manga_etape6.exe absent.json | Fichier absent signalé |

## Les six questions du guide

1. **Objet imbriqué ou tableau ?** Un objet associe des clés à des valeurs. On lit media.cover par son nom. Un tableau ordonne des éléments. characters[0] est son premier personnage.
2. **Comment enregistrer les genres ?** Avec un tableau de chaînes, par exemple `["Sport", "Comédie"]`. Le C++ peut le parcourir dans un vector de string.
3. **Pourquoi regrouper les médias ?** L’objet media rassemble les ressources d’un titre. On peut y ajouter un format sans changer les champs bibliographiques.
4. **Comment noter une inconnue ?** Utiliser null pour une valeur simple. Dans le programme, un optional vide distingue une absence du nombre zéro.
5. **Pourquoi stocker un chemin ?** Une image intégrée alourdit le JSON et rend sa modification difficile. Un chemin relatif permet de déplacer le dossier entier ou de remplacer le fichier indépendamment.
6. **Que décrit un schéma de données ?** Il précise les champs, types, contraintes et valeurs manquantes. Le binôme peut ainsi écrire et relire des fichiers compatibles et construire des tests précis.

## Repères de publication · décembre 2026

Les statuts sont une synthèse éditoriale. Une série en cours peut connaître de courtes pauses. Les transcriptions phonétiques servent à la recherche et ne désignent pas nécessairement des éditions distinctes. Les autres titres restent vides quand aucun alias utile n’a été retenu.

- [Berserk](https://www.youtube.com/watch?v=8atb_sDXLak) — Parution irrégulière
- [Vagabond](https://animehunch.com/vagabond-manga-return-is-not-far-away-publisher-claims/) — En pause
- [One Piece](https://www.viz.com/shonenjump/chapters/one-piece) — En cours
- [Grand Blue](https://kodansha.us/series/grand-blue-dreaming/) — En cours
- [Kingdom](https://us.oricon-group.com/news/7501/) — En cours
- [Real](https://www.thepopverse.com/comics-real-takehiko-inoue-release-schedule-date) — Parution irrégulière
- [3-gatsu no Lion](https://hiwamatanoboru.com/category/3-gatsu-no-lion/) — En cours
- [Yotsuba to!](https://anime.astronerdboy.com/2026/08/yotsuba-manga-volume-16-review.html) — Parution irrégulière
- [Kaoru Hana wa Rin to Saku](https://kodansha.us/series/the-fragrant-flower-blooms-with-dignity/) — En cours
- [Chainsaw Man](https://www.crunchyroll.com/news/latest/2026/3/24/chainsaw-man-manga-ends) — Terminé
- [Sousou no Frieren](https://animecorner.me/frieren-manga-plans-2027-return-new-side-story/) — En pause
- [Hunter x Hunter](https://www.oricon-group.com/news/9345/) — Parution irrégulière
- [One Punch-Man](https://www.viz.com/shonenjump/chapters/one-punch-man) — En cours
- [Black Clover](https://www.crunchyroll.com/news/latest/2026/5/1/black-clover-manga-ends-serialization) — Terminé
- [Spy x Family](https://www.viz.com/shonenjump/chapters/spy-x-family) — En cours
- [Dandadan](https://www.viz.com/shonenjump/chapters/dandadan) — En cours
- [Blue Lock](https://kmanga.kodansha.com/title/10008/episode/370169) — En cours
- [Wind Breaker](https://kmanga.kodansha.com/title/10028/episode/370188) — En cours (version japonaise à confirmer)
- [Sakamoto Days](https://www.oricon-group.com/news/9530/) — Terminé
- [Gachiakuta](https://kodansha.us/series/Gachiakuta/) — En cours
- [Kagurabachi](https://www.viz.com/shonenjump/chapters/kagurabachi) — En cours
- [Hajime no Ippo](https://kmanga.kodansha.com/title/10071/episode/365824) — En cours
- [Nana](https://en.wikipedia.org/wiki/Nana_%28manga%29) — En pause
- [Made in Abyss](https://www.takeshobo.co.jp/sp/made-in-abyss/) — Parution irrégulière
- [Tongari Boushi no Atelier](https://kodansha.us/series/witch-hat-atelier/) — En cours
- [Blue Period](https://kodansha.us/series/blue-Period/) — En cours
- [Record of Ragnarok](https://kitanime.com/anime-to-manga/record-of-ragnarok) — En cours
- [D.Gray-man](https://jumpsq.shueisha.co.jp/contents/oshirase/index260721.html) — Parution interrompue à l’été 2026, reprise à vérifier
