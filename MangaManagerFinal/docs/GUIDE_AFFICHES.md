# Affiches et sources

La table `assets/sources_affiches.json` utilise les 100 identifiants MAL du catalogue; elle provient du répertoire HTML de l'équipe. Il y a 114 liens pour 98 entrées et deux entrées sans lien. Les liens ne garantissent ni l'actualité d'une image ni sa licence : consultez la page source.

## État après contrôle des archives

Les trois archives fournies contiennent 69 visuels pouvant être associés à leur titre. 31 affiches restent à compléter ; plusieurs autres fichiers ont été écartés car le titre représenté était différent ou le visuel était générique. Consultez [Etat_affiches.csv](Etat_affiches.csv), qui recense les 100 entrées. Cinq couvertures ont été remplacées par des visuels promotionnels retrouvés dans les fichiers transmis et identifiés par comparaison avec leurs références : Berserk, Grand Blue, March Comes in Like a Lion, Tokyo Revengers et Komi Can’t Communicate. La couverture manga de Noragami (tome 1) complète provisoirement une fiche auparavant sans image. Le fichier CSV distingue le type de visuel actuel, le type souhaité, l’état de vérification et les références de chaque titre. Les autres éditions et saisons restent à confirmer.

## Importer en une fois
1. Ouvrir Manga Manager, sélectionner un manga, cliquer sur **Source de l’affiche** pour accéder aux pages de référence.
2. Rassembler les fichiers dont vous êtes autorisés à faire usage, par ID manga : par exemple `13.png` pour One Piece, `11.png` pour Naruto, `11592.png` pour Noragami et `656.png` pour Vagabond. JPG, JPEG, PNG et WebP sont acceptés.
3. Cliquer **Importer les affiches**, choisir le dossier contenant les fichiers. Les images décodées sont converties en PNG et enregistrées dans `assets/images`. Les fichiers non fournis restent inchangés.
4. Pour un bandeau large, fournir également `assets/banners/ID.jpg`. Les portraits locaux peuvent être choisis dans la fiche personnage.

Les couvertures et portraits absents sont indiqués comme non fournis. Les ressources fictives de la refonte précédente ne sont pas réutilisées.

## Vidéo et distribution
Le workflow compile les versions graphiques et vérifie les références. Il construit le paquet Windows avec les ressources et capture une vidéo unique, `Demonstration_MangaManager.mp4`. Les anciennes vidéos restent accessibles dans l'historique Git.

