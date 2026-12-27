# Dictionnaire des données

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
