@echo off
cd /d "%~dp0"
chcp 65001 >nul
if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
g++ -std=c++17 -Wall -Wextra -pedantic Application.cpp AudioService.cpp Bibliotheque.cpp ConsoleService.cpp InterfaceConsole.cpp JsonManager.cpp Manga.cpp MediaService.cpp Personnage.cpp main.cpp -o manga_etape12.exe -lshell32 -lwinmm
if errorlevel 1 (
 echo Compilation impossible. Verifiez GCC dans MSYS2 UCRT64.
 pause
 exit /b 1
)
manga_etape12.exe
pause
