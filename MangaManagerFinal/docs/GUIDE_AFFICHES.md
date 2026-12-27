# Affiches et sources

La table `assets/sources_affiches.json` utilise les 100 identifiants MAL du catalogue; elle provient du répertoire HTML de l'équipe. Il y a 114 liens pour 98 entrées et deux entrées sans lien. Les liens ne garantissent ni l'actualité d'une image ni sa licence : consultez la page source.

## Importer en une fois
1. Ouvrir Manga Manager, sélectionner un manga, cliquer sur **Source de l’affiche** pour accéder aux pages de référence.
2. Rassembler les fichiers dont vous êtes autorisés à faire usage, par ID manga : par exemple `13.png` pour One Piece, `11.png` pour Naruto, `11592.png` pour Noragami et `656.png` pour Vagabond. JPG, JPEG, PNG et WebP sont acceptés.
3. Cliquer **Importer les affiches**, choisir le dossier contenant les fichiers. Les images décodées sont converties en PNG et enregistrées dans `assets/images`. Les fichiers non fournis restent inchangés.
4. Pour un bandeau large, fournir également `assets/banners/ID.jpg`. Les portraits locaux peuvent être choisis dans la fiche personnage.

Les couvertures et portraits absents sont indiqués comme non fournis. Les ressources fictives de la refonte précédente ne sont pas réutilisées.

## Vidéo et distribution
Le workflow compile les versions graphiques et vérifie les références. Lorsque 100 images locales sont présentes dans le catalogue final, il construit le paquet Windows avec les ressources et capture une vidéo unique, `Demonstration_MangaManager.mp4`. Les anciennes vidéos restent accessibles dans l'historique Git.
