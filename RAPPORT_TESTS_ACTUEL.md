# Rapport de vérification — TP Manga Manager

## Compilations et tests console effectués

GCC en mode C++17, 15 compilations indépendantes et scénarios dans des dossiers temporaires.
Les scénarios sont adaptés aux fonctions réellement disponibles à chaque étape.

| Dossier | Compilation | Scénarios |
|---|---|---|
| Etape1 | OK | 1/1 OK |
| Etape2 | OK | 1/1 OK |
| Etape3 | OK | 1/1 OK |
| Etape4 | OK | 4/4 OK |
| Etape5 | OK | 4/4 OK |
| Etape6 | OK | 5/5 OK |
| Etape7 | OK | 5/5 OK |
| Etape8 | OK | 6/6 OK |
| Etape9 | OK | 6/6 OK |
| Etape_10 | OK | 7/7 OK |
| Etape_11 | OK | 8/8 OK |
| Etape_12 | OK | 8/8 OK |
| ExtensionGraphique | OK | 8/8 OK |
| MangaManagerExpert | OK | 8/8 OK |
| MangaManagerFinal | OK | 8/8 OK |

## Contrôles complémentaires effectués

| Contrôle | Résultat |
|---|---|
| Catalogue C++ réel : ID uniques et chargement | 100 mangas, 0 ignoré |
| Personnages, fichiers et références — dès l’étape 9 | 104/104 PNG lisibles, correspondance des ID et empreintes vérifiée |
| Données de personnages | 52 âges, 51 tailles ; références et repères narratifs |
| Couvertures | 100/100 PNG lisibles dans les trois extensions |
| Vidéos individuelles | 100/100 MP4, H.264, 1280 × 720, 20 s ; décodage à mi-parcours |
| Synchronisation médias | Empreintes identiques dans les trois versions graphiques |
| Synopsis, titre et genres présents | 100/100 |
| Recherche | Par titre, ID, casse, genre et absence de résultat : OK |
| Tris et filtres | ID, titre, chapitres, score, multi-critères, score minimal, classement : OK |
| CRUD et sauvegarde | 12 scénarios réussis pour l’étape 12 et pour chacune des 3 extensions console |
| Cas limites | 6 réussis : absence du fichier, JSON invalide, null, score absent, ID dupliqué, médias absents |
| Profils | Isolation, favoris, progression, recommandations, persistance : OK |
| API hors ligne | Identité, cache, conservation des données et réponses invalides : OK |

Les logs bruts et le relevé JSON sont dans [rapports/](rapports/). Le contrôle de la correspondance des portraits est un contrôle par identifiant ; il ne certifie pas l’identité visuelle de chaque dessin. Les synopsis et genres ont été contrôlés pour leur présence, pas révisés ligne à ligne avec les œuvres originales. Les références des âges et tailles sont officielles ou secondaires ; elles ne sont pas universelles pour tous les arcs. Les autres champs restent non renseignés plutôt qu’inventés.

## Tests non exécutés ici

Les dépendances de développement Qt 6 et son backend de lecture ne sont pas disponibles dans l’environnement Linux de vérification. Les changements graphiques (portraits plus grands, thème floral, lecteur chronologique) ont été préparés dans les sources mais n’ont pas été compilés ni exécutés ici dans une vraie fenêtre Qt. Les contrôles métier et le décodage FFmpeg ne remplacent pas les essais des widgets ni du son. L’API distante n’a pas été testée.

## Sur votre PC Windows

1. Extraire complètement l’archive. Ouvrir le dossier contenant README.md et Lancer_MangaManagerFinal.bat.
2. Lancer Lancer_MangaManagerFinal.bat ; vérifier l’affichage des portraits Naruto, Sasuke, Luffy et Zoro, la recherche, les tris et les filtres.
3. Fermer l’application et lancer Tester_MangaManagerFinal.bat ; il compile, exécute les tests C++ puis le test Qt et crée MangaManagerFinal/rapport_interface.txt.
4. La nouvelle présentation des données/tests console est déjà à la racine : Presentation_MangaManager.mp4. Elle n’est pas une capture d’écran de Qt.
5. Pour créer la vidéo montrant réellement la nouvelle application, lancer Generer_Demonstration.bat (Qt et FFmpeg requis). Ce script génère Demonstration_MangaManager.mp4 et l’ouvre dans le lecteur Windows. L’ancienne démonstration reste archivée dans MangaManagerFinal/docs/Demonstration_historique.mp4.

Aucun changement n’a été envoyé sur GitHub.
