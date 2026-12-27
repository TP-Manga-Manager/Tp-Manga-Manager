# Manga Manager V4 — refonte de l'expérience graphique

## Interface

La navigation horizontale est compacte et intègre la recherche ; le menu Outils rassemble les actions secondaires. Le bandeau est peint avec une illustration panoramique et un dégradé qui garantit la lisibilité du texte. La galerie affiche de grandes cartes illustrées, homogènes, avec une bordure violette de sélection. La sélection d'accueil affiche One Piece, Naruto, Bleach, Fullmetal Alchemist, Death Note et Dragon Ball, puis les autres mangas ; le classement Top 5 conserve le tri par score. Le catalogue complet reste accessible grâce à la pagination et au défilement horizontal. Les filtres, le CRUD, la navigation, les personnages, les médias et les profils restent accessibles.

## Ressources graphiques

Les 100 scènes sont des illustrations **originales thématiques** spécialement réalisées pour le catalogue. Elles ne reproduisent ni des affiches officielles, ni des couvertures commerciales, ni les personnages protégés. Elles remplacent les anciennes vignettes abstraites dans les trois extensions uniquement. Les portraits de rôle sont également originaux, identifiés comme illustrations de rôle ; si un vrai portrait autorisé est fourni dans le catalogue, il prend la priorité. Le panorama d'aventure maritime est une scène originale, pas une reproduction de One Piece.

La provenance est documentée dans le dossier IllustrationsV4. Les planches 5×5 sont découpées en 100 PNG distincts par le script de distribution. Les fichiers sont nommés par ID et le catalogue JSON de l'étape 12 reste compatible. Ne pas relancer ce script sur une copie personnelle contenant des affiches que vous avez déjà remplacées. Pour renouveler les affiches avec des fichiers autorisés, employer le bouton **Importer les affiches** (un dossier en une seule opération).

## Démonstration

Le mode `--demo-frames` capture les widgets réellement rendus par Qt : sélection de cartes, défilement, recherche progressive, Top 5, personnages et onglets. GitHub Actions encode ces captures en MP4 ; aucune musique ni bande-annonce commerciale n'est ajoutée. Les captures de la V4 sont publiées dans `docs/CapturesV4` après réussite de la compilation, avec la vidéo à la racine du dépôt.

## Vérification et installation

Le workflow V4 construit les trois applications Qt sur Linux, vérifie 100 images différentes et décodables, lance les tests métier et génère la vidéo ; la tâche Windows produit une archive portable. Consultez le résultat du workflow avant utilisation. Les étapes 1 à 12 restent inchangées. La validation visuelle finale se fait sur le PC de présentation.
