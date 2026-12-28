@echo off
setlocal
cd /d "%~dp0MangaManagerFinal"
if exist "C:\msys64\ucrt64\bin\cmake.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto erreur
cmake --build build -j2
if errorlevel 1 goto erreur
ctest --test-dir build --output-on-failure
if errorlevel 1 goto erreur
if exist "rapport_interface.txt" del "rapport_interface.txt"
start "" /wait ".\build\manga_graphique.exe" --test-interface "%CD%\rapport_interface.txt"
set "RESULTAT=%ERRORLEVEL%"
if exist "rapport_interface.txt" type "rapport_interface.txt"
if not "%RESULTAT%"=="0" goto erreur
findstr /B "FAIL" rapport_interface.txt >nul && goto erreur
if not exist "rapport_interface.txt" goto erreur
echo Tests Qt termines. Rapport : MangaManagerFinal\rapport_interface.txt
pause
exit /b 0
:erreur
echo Un test ou la compilation a echoue. Examiner les messages.
pause
exit /b 1
