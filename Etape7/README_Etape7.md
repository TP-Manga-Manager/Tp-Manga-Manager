# Manga Manager — Etape 7 : images et videos

## Objectif
Poursuite de l'Etape6 du groupe. Le menu principal et la logique de recherche,
de tri, de filtrage et de gestion en memoire restent les memes. On choisit un
manga via les details, puis sa couverture ou sa bande-annonce.

### Installation (Windows, VS Code / PowerShell)
Depuis le dossier principal du projet, extraire cette archive dans Etape7.
Copier le json.hpp de l'Etape6 et le catalogue enrichi sous le nom mangas.json.
Ne pas modifier les dossiers des etapes precedentes.

```powershell
cd "$env:USERPROFILE\Desktop\Tp Manga Manager"
Expand-Archive -LiteralPath "$env:USERPROFILE\Downloads\Etape7_corrigee.zip" -DestinationPath .\Etape7
Copy-Item .\Etape6\json.hpp .\Etape7\json.hpp
Copy-Item .\Etape6\mangas_enrichis.json .\Etape7\mangas.json
cd Etape7
g++ -std=c++17 -Wall -Wextra main.cpp Manga.cpp Bibliotheque.cpp Application.cpp MediaService.cpp -o manga_etape7.exe -lshell32
.\manga_etape7.exe
```

Si, apres validation, votre fichier enrichi s'appelle deja mangas.json dans
Etape6, copier ce fichier a la place de mangas_enrichis.json. Si Windows a
ajoute un suffixe (1) au nom du ZIP, adapter le nom dans Expand-Archive.
Executer uniquement les commandes depuis le terminal PowerShell indique.

Aucune nouvelle installation C++ n'est exigee : MinGW-w64/UCRT64 fournit
l'API ShellExecuteW via shell32. Windows doit disposer d'un visualiseur
d'images et d'un lecteur video compatibles avec les formats choisis
(par exemple les lecteurs deja associes aux fichiers PNG et MP4).
La compilation Linux utilise -std=c++17, sans -lshell32, et l'ouverture
utilise xdg-open (open sur macOS) si un environnement graphique est present.

## Nouvelles responsabilites
- MediaService.h/.cpp : verifie le chemin relatif, le type et l'existence;
  ouvre le fichier avec le lecteur par defaut (aucune commande shell).
- Application : option 5 (details), puis sous-menu images/videos.
- Methode de chargement JSON : conserve celle de l'Etape6, lit media.cover
  et media.trailer. Un chemin absent/null reste inconnu.
- Pas de sauvegarde definitive des modifications avant l'Etape12.

## Demonstration concrete
Le dossier assets contient une couverture originale fictive (PNG) et une
courte animation promotionnelle silencieuse (MP4) pour Les Archives du Vent,
un titre de demonstration, pas un manga commercial. Ce contenu n'est pas
presente comme une couverture ou bande-annonce officielle d'une oeuvre.
Le catalogue reel des 100 mangas est conserve separement : vous pouvez
ajouter des chemins vers vos propres ressources ou des ressources autorisees
aux champs cover et trailer. Les fichiers demo ne pretendent pas representer
Berserk ou d'autres oeuvres existantes.

```powershell
.\manga_etape7.exe tests/mangas_test_etape7.json
```

- 5 puis 101 puis 1 : ouverture du PNG dans le visualiseur externe.
- Fermer le visualiseur ou revenir a VS Code ; 2 : ouvrir la video MP4.
- 0 : revenir au menu principal.
- 5 puis 102 puis 1 : chemin inexistant, message explicite sans plantage.
- 2 : meme test pour la video, puis 0 pour revenir.
- 5 puis 103 puis 1 : refus d'un chemin qui sort du projet.
- 0 pour revenir, 0 pour quitter.

Les chemins relatifs partent du dossier Etape7. Exemples JSON :

```json
"media": {
  "cover": "assets/images/archives_du_vent.png",
  "trailer": "assets/videos/archives_du_vent_demo.mp4",
  "audio": null
}
```

Ne pas utiliser ces deux chemins comme s'il s'agissait d'images officielles
d'un manga commercial. Pour le catalogue principal, choisir un fichier
autorise, le copier dans assets, puis renseigner son chemin dans le JSON.

## Limites et validation
- Une console standard n'affiche pas nativement un PNG ou une video : cette
  solution ouvre une application externe et conserve le menu console.
- La verification n'ouvre que les fichiers locaux reconnus, jamais une
  commande shell construite depuis le JSON, ni un chemin hors du projet.
- La compatibilite d'un codec depend du lecteur installe. Si le lancement
  echoue, un message du service (ou le lecteur lui-meme) le signale.
- La compilation et les controles de chemins ont ete testes sous Linux.
  Tester l'ouverture effective des deux fichiers sur le PC Windows du groupe.
- Le defi facultatif de galerie n'est pas implemente.

Bibliotheques : C++17, STL, nlohmann/json (header de l'Etape6),
ShellExecuteW (API systeme Windows, shell32) ; posix_spawnp et xdg-open/open
pour le parcours Unix. Les ressources de test sont originales et silencieuses.
