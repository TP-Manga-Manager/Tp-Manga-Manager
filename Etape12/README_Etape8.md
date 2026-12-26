# Manga Manager — Etape 8 : gestion du son

Cette version reprend completement l'Etape7 et ajoute AudioService.h/.cpp.
Le menu principal garde les options de l'Etape5. Dans les details d'un
manga, le sous-menu multimedia propose aussi "Gestion du son".

## Installation (Windows, PowerShell)
Une fois l'Etape7 verifiee et fermee, revenir au dossier principal :

```powershell
cd "$env:USERPROFILE\Desktop\Tp Manga Manager"
Expand-Archive -LiteralPath "$env:USERPROFILE\Downloads\Etape8_corrigee.zip" -DestinationPath .\Etape8
Copy-Item .\Etape7\json.hpp .\Etape8\json.hpp
Copy-Item .\Etape7\mangas.json .\Etape8\mangas.json
cd Etape8
g++ -std=c++17 -Wall -Wextra main.cpp Manga.cpp Bibliotheque.cpp Application.cpp MediaService.cpp AudioService.cpp -o manga_etape8.exe -lshell32 -lwinmm
.\manga_etape8.exe
```

Adapter le nom de l'archive si Windows a ajoute un suffixe (1). Ne jamais
inclure les outils avec un second main dans la compilation.
Les bibliotheques shell32 et winmm font partie de Windows/MinGW-w64.
Aucun nouveau framework a installer.

## Fonctionnalites
- Chemin de la piste dans media.audio.file (ou audio sous forme de chaine).
- Parametres de piste charges depuis le JSON (enabled, volume).
- Boutons via le menu console : Play, Pause, Resume, Stop.
- Son global et piste activables/desactivables independamment.
- Volumes global et par piste valides de 0 a 100, rejet des valeurs hors plage.
- Volume effectif = volume global x volume piste / 100, en pourcentage.
- Verification du fichier avant ouverture, message en cas d'erreur MCI.
- La lecture Windows est asynchrone et le menu reste accessible.
- Arret et fermeture du lecteur au changement de manga et a la fermeture
  normale de l'application ; detection de fin naturelle de lecture.
- Le volume et l'activation choisis restent en memoire pendant la session.
  La persistance des modifications utilisateur n'est pas encore implementee.

Exemple JSON (manga fictif dans le jeu de tests) :

```json
"media": {
  "cover": "assets/images/archives_du_vent.png",
  "trailer": "assets/videos/archives_du_vent_demo.mp4",
  "audio": {
    "file": "assets/audio/archives_du_vent_ambiance.mp3",
    "enabled": true,
    "volume": 70
  }
}
```

La piste fournie contient une ambiance non musicale de vent et de papier,
generee pour ce test, editee et convertie en MP3. Elle n'est pas un
générique commercial ni une piste officielle de manga. Le fichier dure
environ 27 secondes ; vous pouvez relancer Play pour recommencer.

## Tester sur le PC Windows

```powershell
.\manga_etape8.exe tests/mangas_test_etape8.json
```

1. Menu 5, ID 101, puis 3 : gestion du son.
2. 1 : demarrer. Ecouter et verifier l'etat "En lecture".
3. 2 : mettre en pause avant la fin du son. Verifier "En pause".
4. 3 : reprendre.
5. 6 puis 100 : volume global 100 ; 7 puis 50 : volume piste 50.
   Observer le volume effectif 50 %. Tester aussi 0 pour le silence.
6. 6 puis 150 : valeur refusee, ancien reglage conserve.
7. 4 : arreter. 5 : desactiver le son global puis 1 : lecture refusee.
8. 5 puis 1 : reactiver et relancer. 8 : desactiver la piste.
9. 0 puis 0 : revenir au menu principal.
10. 5, ID 102, 3, 1 : piste inexistante, message sans plantage.
11. Retour au menu principal, 5, ID 103, 3, 1 : piste desactivee par
    le JSON ; activer avec 8 et jouer avec 1. 0, 0, 0 pour quitter.

Le catalogue de demonstration est distinct des 100 mangas reels. Ajouter
des chemins vers des fichiers personnels ou autorises dans le catalogue
principal si le groupe en dispose. Ne pas presenter des ressources de
demonstration comme des musiques ou images officielles.

## Limites et bibliotheques
La lecture reelle utilise MCI (mciSendStringW, winmm), technologie native
Windows ; MP3 est le format de demonstration, WAV/WMA sont acceptes mais
leur prise en charge depend du pilote/codecs. Les erreurs reelles sont
signalees et ne simulent pas une lecture. La version Linux est compilable
pour verifier le modele, le menu, la validation des chemins et le volume,
mais ne joue pas l'audio. Les fonctions natives doivent etre testees sur
Windows avant de valider cette etape definitivement.

C++17, STL, nlohmann/json, shell32 et winmm. Pas de telechargement de
musique commerciale, pas de lecteur externe pour les controles audio.
La musique d'ambiance independante du manga (defi facultatif) n'est pas
implemente. Les etapes 9 a 12 restent a realiser.
