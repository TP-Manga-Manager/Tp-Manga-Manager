@echo off
setlocal
cd /d "%~dp0"
set "RACINE=%CD%"
if exist "C:\msys64\ucrt64\bin\cmake.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
where ffmpeg >nul 2>&1
if errorlevel 1 (
  echo FFmpeg est necessaire pour encoder la video. Installez-le dans MSYS2 UCRT64 ou ajoutez-le au PATH.
  pause
  exit /b 1
)
cd /d "%RACINE%\MangaManagerFinal"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto erreur
cmake --build build --target manga_graphique -j2
if errorlevel 1 goto erreur
set "CAPTURES=%TEMP%\MangaManagerDemo_%RANDOM%_%RANDOM%"
mkdir "%CAPTURES%"
if errorlevel 1 goto erreur
start "" /wait ".\build\manga_graphique.exe" --demo-frames "%CAPTURES%"
if errorlevel 1 goto erreur
ffmpeg -hide_banner -loglevel error -y -framerate 10 -i "%CAPTURES%\frame-%%04d.jpg" -vf "scale=1280:820:force_original_aspect_ratio=decrease,pad=1280:820:(ow-iw)/2:(oh-ih)/2:color=0x0d1121,fps=25" -c:v libx264 -crf 20 -preset fast -pix_fmt yuv420p -movflags +faststart "%RACINE%\Demonstration_MangaManager.mp4"
if errorlevel 1 goto erreur
echo Video de la vraie application creee : "%RACINE%\Demonstration_MangaManager.mp4"
start "" "%RACINE%\Demonstration_MangaManager.mp4"
pause
exit /b 0
:erreur
echo La demonstration n'a pas ete produite. Lire les erreurs affichees.
pause
exit /b 1
