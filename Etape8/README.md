# Manga Manager · Étape 8
## Lecture audio sous Windows

Lancer le programme avec Lancer.bat. Au menu principal, entrer 5 puis 13 puis 3. Démarrer la piste avec 1. Appuyer sur 2 avant la fin des 27 secondes, puis sur 3 pour continuer et 4 pour arrêter. Revenir avec 0. Le choix 11 du menu principal pilote la musique de fond de 20 secondes. Les deux lecteurs ont des commandes individuelles. La musique continue pendant la navigation jusqu’à la fin de la piste ou son arrêt.

- 5 coupe ou réactive le son global. Après coupure il faut relancer la lecture.
- 6 règle le volume global et 7 le volume du lecteur. Essayer 0 puis 100 et vérifier le refus de -1 ou 101. À 50 % global et 40 % individuel, le niveau effectif est de 20 %.
- 8 active ou désactive uniquement la piste sélectionnée. Changer de manga arrête la piste précédente et charge les paramètres JSON du nouveau titre.
- La piste commune est le MP3 du projet Archives du Vent. Chaque fiche la référence explicitement dans media.audio.file, avec enabled et volume. La piste indépendante provient de MangaManagerFinal/assets/audio/ambiance_lecture.mp3. Ce sont des pistes du TP, sans musiques officielles des séries.
- Le service Windows MCI de winmm utilise deux alias distincts. AudioService ferme les ressources à l’arrêt ou à sa destruction. Un fichier absent déclenche un message du service média. Le pilote signale un fichier illisible. Sur Linux et macOS, la console valide les chemins et les volumes, sans lecture MCI.
- Test interactif Windows, volume modéré recommandé. Exécuter python tests/audio.py ./manga_etape8.exe. Le script démarre les pistes et contrôle les retours de la console. Tester également avec tests/mangas_test_etape8.json, ID 102 pour un fichier manquant et ID 103 pour une piste désactivée.
- Documentation MCI https://learn.microsoft.com/windows/win32/multimedia/mci-command-strings

## Réponses aux cinq questions sur le son

1. Un effet court accompagne un événement. Une piste longue accompagne une scène ou une session et peut être lue progressivement.
2. La pause garde la position. L’arrêt libère ici la piste et la prochaine lecture reprend au début.
3. Borner le volume de 0 à 100 évite les valeurs non prises en charge et facilite le calcul du niveau combiné.
4. Un service audio isole les appels au pilote. Le menu peut changer sans réécrire la gestion des fichiers.
5. Une ressource chargée occupe de la mémoire ou mobilise le lecteur. Son propriétaire doit la libérer à la fermeture, lors du changement de piste et en cas d’erreur.

## Essai rapide sous Windows

1. Extraire toute l’archive. Garder les fichiers et sous-dossiers ensemble.
2. Garder mangas.json et assets à côté des sources. Les médias fonctionnent hors ligne.
3. Pour tester le programme du TP, double-cliquer sur Lancer.bat. Il compile le C++ puis lance la console avec g++ du PATH ou de C:\msys64\ucrt64\bin. Aucun exécutable précompilé n’est livré. Qt et Internet sont inutiles.
4. Dans la console, saisir 10 puis Entrée. Choisir 1 pour l’image de « Les Archives du Vent », puis 2 pour sa bande-annonce muette de 8 secondes. Revenir à la console avec Alt+Tab ou fermer le lecteur, puis saisir 0.
5. Choisir 9 pour la galerie. 1 ouvre la couverture courante, 3 et 4 changent de titre, 5 affiche la fiche, 6 sélectionne une position entre 1 et 100. Après un changement, appuyer sur 1 pour ouvrir la nouvelle image. La position dépend du tri.
6. Pour un titre précis, choisir 5 au menu principal puis saisir son ID, par exemple 144267. Choisir 1 puis 2 pour ouvrir la couverture puis le clip du titre choisi. Saisir 0 deux fois pour quitter.

## Compilation manuelle

Dans le dossier Etape8 avec MSYS2 UCRT64 et GCC C++17, exécuter

    g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Application.cpp Bibliotheque.cpp Manga.cpp MediaService.cpp AudioService.cpp -o manga_etape8.exe -lshell32 -lwinmm
    ./manga_etape8.exe

Sous Linux ou macOS, depuis Etape7

    g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o manga_etape8
    ./manga_etape8

Le projet inclut nlohmann/json 3.11.3 dans json.hpp. Les chemins partent du dossier de lancement. Utiliser un visualiseur PNG et un lecteur MP4/H.264 associés aux fichiers, par exemple Photos et VLC sous Windows. Sous Linux, prévoir une session graphique avec xdg-open. Si le lecteur ne démarre pas, vérifier l’association des fichiers et le dossier courant. Le programme peut vérifier l’envoi au lecteur, mais seul le lecteur sait si le décodage réussit.

## Du JSON à l’écran

- Bibliotheque.cpp lit media.cover et media.trailer pour chaque objet. Une valeur null donne une chaîne vide. Manga conserve ces chemins dans Media.
- Application.cpp récupère une fiche par identifiant ou parcourt le vector par position. La galerie consulte le vecteur en lecture seule. Les indices reviennent au début après la dernière fiche.
- MediaService.cpp vérifie le chemin relatif, sa destination dans le projet, l’extension et la présence du fichier. Il demande ensuite au système de l’ouvrir. La fiche reste accessible.
- En l’absence d’image, un résumé texte prend le relais. Une vidéo manquante déclenche un message et indique comment accéder à la démonstration indépendante.
- Le choix 10 lit demo.json dans une deuxième bibliothèque. Le manga fictif ne change ni le classement ni le nombre de titres du catalogue.

## Remplacer un média

Copier un fichier personnel ou autorisé dans assets/images ou assets/videos. Dans mangas.json, rechercher le bon mal_id puis modifier uniquement les valeurs cover et trailer de son objet media. Conserver le bloc audio et les autres champs. Exemple de chemins pour des fichiers que vous aurez ajoutés vous-mêmes

    "cover": "assets/images/mon_image.png",
    "trailer": "assets/videos/ma_video.mp4"

Utiliser null sans guillemets en cas d’absence. Enregistrer en UTF-8 puis relancer le programme. La gestion persistante par le menu relève de l’étape 12.

## Sources et périmètre

Copie de travail de https://github.com/TP-Manga-Manager/Tp-Manga-Manager/tree/main/Etape7
Le catalogue de départ attribuait 119161 à deux titres. L’identifiant 144267 de Kaoru Hana wa Rin to Saku provient de MangaManagerFinal/mangas.json du même dépôt. Spy x Family conserve 119161. Les autres données descriptives de l’étape 6 sont conservées, y compris les champs inconnus.

Les 100 PNG numérotés par ID sont des compositions graphiques alternatives originales créées pour ce TP. Le titre, la palette et les motifs constituent une série graphique indépendante des illustrations d’éditeur. Chaque chemin trailer pointe vers un MP4 muet de 12 secondes, créé pour ce TP avec une couverture, un résumé français et des fondus. Ces présentations sur carton fixe ne sont pas des bandes-annonces commerciales. L’image et le MP4 de démonstration proviennent du dossier Etape7/assets du groupe. Le fichier demo.json reprend la première fiche fictive du jeu de tests. L’étape 7 du guide, pages 11 et 12, prévoit une couverture et une bande-annonce consultables avec repli, ainsi qu’une galerie facultative.

## Tests et soutenance

Après compilation, lancer avec Python 3 depuis Etape7

    python tests/verifier.py ./manga_etape8.exe

Sous Linux utiliser python3 tests/verifier.py ./manga_etape8. Le test vérifie les 100 ID, les chemins des PNG, la navigation, une fiche par ID, le repli et les fichiers de démonstration. Pour reproduire manuellement les erreurs, lancer le programme avec tests/mangas_test_etape7.json en argument. Choisir 5 puis 102 pour deux fichiers introuvables, 103 pour un chemin hors projet, 104 pour des médias absents. Les avertissements du petit catalogue de test sont intentionnels.

Contrôles effectués sous Linux avec GCC, décodage des 100 PNG et du MP4, transmission des chemins à un lecteur simulé. À vérifier sous Windows avec les vrais lecteurs par défaut.

## Cinq questions du guide

1. Une console standard écrit du texte. Quelques terminaux spécialisés affichent des images avec des extensions particulières. Un lecteur externe est plus portable.
2. Un chemin relatif désigne un fichier depuis un dossier de départ. Le groupe peut déplacer tout le dossier sans réécrire les chemins.
3. Avec un lecteur externe, le système ouvre une autre fenêtre. Avec un composant intégré, le développeur contrôle directement le rendu dans la fenêtre de l’application.
4. system() interprète une commande via le shell. Les caractères spéciaux et les différences entre systèmes compliquent le traitement. Ici ShellExecuteW sous Windows ou posix_spawnp sous Linux et macOS reçoivent le fichier séparément.
5. SFML Graphics sert au dessin et à l’affichage de textures. SDL_image charge différents formats d’images. Qt Multimedia fournit notamment la lecture audio et vidéo.

## Données du catalogue

La recherche par mot clé couvre les titres, alias, auteurs et genres. Les 100 fiches conservent les données du catalogue enrichi. Les fiches 117195 et 107237 correspondent à des identifications provisoires. Voir CATALOGUE.md pour les champs et les sources.
