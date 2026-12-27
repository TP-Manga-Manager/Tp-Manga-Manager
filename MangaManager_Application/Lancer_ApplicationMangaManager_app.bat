@echo off
cd /d "%~dp0"
if not exist manga_graphique.exe (
  echo L'executable est absent. Extraire l'archive portable V3 complete.
  pause
  exit /b 1
)
start "" "%~dp0manga_graphique.exe" "%~dp0mangas.json"
