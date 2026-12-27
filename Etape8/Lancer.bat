@echo off
chcp 65001 >nul
cd /d "%~dp0"
if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
where g++ >nul 2>&1
if errorlevel 1 (
 echo Compilateur g++ introuvable. Consultez le README.
 pause
 exit /b 1
)
echo Compilation C++17 ...
g++ -std=c++17 -Wall -Wextra main.cpp Application.cpp Bibliotheque.cpp Manga.cpp MediaService.cpp AudioService.cpp -o manga_etape8.exe -lshell32 -lwinmm
if errorlevel 1 (
 pause
 exit /b 1
)
manga_etape8.exe
pause
