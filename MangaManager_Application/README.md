# Manga Manager — application Windows V3

La version portable V3 est construite depuis les sources de [MangaManagerFinal](../MangaManagerFinal/) par le workflow [Manga Manager V3](https://github.com/TP-Manga-Manager/Tp-Manga-Manager/actions/workflows/manga-v3.yml).

1. Ouvrir la dernière exécution **réussie** de ce workflow sur la branche V3.
2. Télécharger l'artefact `MangaManager_Application_V3` (il contient un ZIP).
3. Extraire entièrement `MangaManager_Application_V3.zip`.
4. Double-cliquer sur `Lancer_ApplicationMangaManager_app.bat`.

Le ZIP doit contenir les exécutables, les bibliothèques Qt, `assets/` et les 100 fiches `mangas.json`. L'ancien téléchargement v1.0 correspond à l'ancienne interface, pas à cette refonte. Tant que le workflow n'a pas réussi, la version portable V3 n'est pas validée.

Si nécessaire, [compiler les sources](../MangaManagerFinal/README_FINAL.md) depuis MSYS2 UCRT64. 
