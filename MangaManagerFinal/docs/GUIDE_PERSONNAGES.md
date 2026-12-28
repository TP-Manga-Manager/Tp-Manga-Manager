# Portraits et informations des personnages

Les 104 entrées contenaient initialement des champs âge, taille et image vides. Il ne faut pas confondre le champ facultatif avec l’échec du chargement JSON : les personnages sont bien présents.

- 52 âges, 51 tailles ont été renseignés ; le fichier `assets/sources_personnages.json` donne le repère narratif et la source. Les références secondaires restent à confirmer avec les fiches d’éditeurs lorsque celles-ci existent.
- Dans un manga, l’âge ou la taille peut varier selon l’arc. Pour les personnages dont la donnée n’a pas été vérifiée, elle reste non documentée, sans valeur inventée.
- Les 104 fichiers fournis par l’équipe sont intégrés, normalisés en PNG et associés par identifiant. Le fichier Futaba Yoshioka a été renommé de 242948_1.png en 24294_1.png. Les initiales restent un repli technique pour les futures fiches sans image. Les droits de diffusion et l’identité visuelle de chaque portrait restent à confirmer par l’équipe.

## Depuis l’application

1. Choisir un manga dans le catalogue.
2. Ouvrir l’onglet Personnages puis sélectionner la ligne.
3. Cliquer sur Modifier le personnage.
4. Cliquer sur Choisir un portrait autorisé, choisir son fichier PNG/JPG/WebP et enregistrer. Le programme copie le fichier dans le dossier assets/images/personnages du catalogue courant.

## Pour importer plusieurs portraits

Depuis le dossier du projet, ouvrir un terminal. Nommer les images par identifiant manga et personnage, par exemple `11_1.png` pour Naruto et `11_2.png` pour Sasuke. Les 104 noms attendus figurent dans `outils/liste_personnages.csv`. Si Python et Pillow sont disponibles :

```powershell
python .\outils\importer_portraits.py "C:\MesPortraits" --autorises
```

Les trois versions graphiques sont synchronisées en un seul import. Les images de couverture et vidéos existantes restent intactes. L’import n’effectue aucun téléchargement.
