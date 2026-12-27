# Refonte V3 — vérification et médias

## Ce qui change

- Les 12 étapes historiques restent inchangées. Les trois extensions réutilisent maintenant le catalogue et les fichiers métier de l'étape 12.
- Menu horizontal par défaut, alternatives conservées (haut, bas, gauche, droite) ; F11 et Échap.
- Bannière de la fiche sélectionnée, galerie d'affiches défilant horizontalement, pagination, genres, recherche par titre, ID, alias et auteur, Top 5.
- Rangée de personnages dépendant des données JSON ; les portraits absents sont indiqués sans inventer d'images.
- Fiche détaillée et onglets en dessous de la galerie : la vidéo ne recouvre pas les cartes.
- Import local d'affiches : choisir en une fois un dossier de fichiers nommés par identifiant (`13.png`, `11592.jpg`, etc.). PNG, JPEG et WebP sont convertis en PNG et écrits de manière atomique. Les données non fournies restent inchangées. Les identifiants sont ceux du catalogue interne, pas nécessairement ceux d'une adaptation animée.
- Les fonctions spécifiques de chaque version sont conservées : gestion CRUD, médias, profils/suivi (Expert et Final), API/cache et ambiance (Final).

## Images et droits

Les 100 chemins de couvertures ainsi que les clips du catalogue de l'étape 12 sont repris depuis le dépôt. Ces visuels existants ne sont pas tous des affiches promotionnelles récentes ; les vignettes locales restent des vignettes de remplacement. Le guide demande des médias personnels, libres ou autorisés. Ne pas récupérer ni redistribuer sans autorisation des affiches, des couvertures, des portraits ou des bandes-annonces protégés. Pour les nouvelles affiches, utiliser les fichiers dont vous disposez avec permission et le bouton **Importer les affiches**. Enregistrez la provenance et la licence dans `docs/SOURCES_AFFICHES.csv`. Une affiche de manga papier autorisée est une option pour un manga sans adaptation officielle (par exemple Vagabond et 20th Century Boys), pas une obligation.

## Statut des tests

- Compilation console C++17 des étapes 1 à 12 : réussie ; les 12 dossiers sont identiques à la branche historique.
- Les 12 scénarios de CRUD, sauvegarde et redémarrage : réussis.
- 6 cas limites de la console : réussis.
- Trois compilations Qt sous Linux réussies : ExtensionGraphique, Expert et Final. Les 7 captures du programme et la vidéo de 28 secondes ont été générées et vérifiées.
- Tests de profils et API/cache réussis.
- Compilation Windows réussie dans [le workflow du projet](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/runs/52179148641).
- Vérifier le rendu et la lecture audio/vidéo sur le PC Windows avant remise.
- Les captures historiques et la vidéo V2 ne représentent pas la V3 ; voir [la vidéo générée par Qt](../../Demonstration_MangaManager_V3.mp4).

## Démonstration reproductible

Sur un environnement avec Qt 6 et FFmpeg, depuis le dossier MangaManagerFinal après compilation :

```bash
./build/manga_graphique --demo-frames captures-v3
ffmpeg -framerate 1/4 -i captures-v3/vue-%02d.png -vf "scale=1280:900:force_original_aspect_ratio=decrease,pad=1280:900:(ow-iw)/2:(oh-ih)/2,fps=25" -c:v libx264 -pix_fmt yuv420p -movflags +faststart Demonstration_MangaManager_V3.mp4
```

Sous Windows, le nom de l'exécutable se termine par `.exe`.
Le mode de capture enregistre les fenêtres rendues par le vrai programme : catalogue, recherche de Noragami, Top 5, recherche de Luffy et les trois onglets de la fiche One Piece. La vidéo créée à partir de ces captures est muette, sans musique ni art ajouté. Le workflow réalise ces opérations et propose les captures et le MP4 comme artefacts après compilation.
