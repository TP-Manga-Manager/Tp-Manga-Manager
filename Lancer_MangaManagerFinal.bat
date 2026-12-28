@echo off
setlocal
cd /d "%~dp0MangaManagerFinal"
if exist "C:\msys64\ucrt64\bin\cmake.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
where cmake >nul 2>&1
if errorlevel 1 goto missing
where ninja >nul 2>&1
if errorlevel 1 goto missing
where g++ >nul 2>&1
if errorlevel 1 goto missing
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto fail
cmake --build build --target manga_graphique -j2
if errorlevel 1 goto fail
".\build\manga_graphique.exe"
exit /b %errorlevel%
:missing
echo Installer MSYS2 UCRT64, GCC, CMake, Ninja et Qt 6 Multimedia.
echo Consulter MangaManagerFinal\README_FINAL.md.
pause
exit /b 1
:fail
echo Compilation non terminee. Lire les messages ci-dessus.
pause
exit /b 1
