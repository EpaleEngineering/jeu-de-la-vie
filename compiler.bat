@echo off
rem Compile le projet (SFML est telecharge la premiere fois), lance les tests puis le jeu
rem Utilisation :
rem   compiler.bat                 -> joue grille_exemple.txt
rem   compiler.bat ma_grille.txt   -> joue ma_grille.txt
rem   compiler.bat --sans-lancer   -> compile et teste sans lancer le jeu
setlocal
set "MINGW=C:\Users\maxen\Qt\Tools\mingw1310_64"
set "PATH=%MINGW%\bin;%PATH%"
cd /d "%~dp0"

cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release "-DCMAKE_CXX_COMPILER=%MINGW%\bin\g++.exe" "-DCMAKE_MAKE_PROGRAM=%MINGW%\bin\mingw32-make.exe" || goto erreur
cmake --build build || goto erreur
build\tests_jeu_de_la_vie.exe || goto erreur

if "%~1"=="--sans-lancer" exit /b 0

set "GRILLE=%~1"
if "%GRILLE%"=="" set "GRILLE=grille_exemple.txt"

rem Lance directement le jeu : les erreurs de lecture s'affichent dans ce terminal
build\jeu_de_la_vie.exe "%GRILLE%" || goto erreur
exit /b 0

:erreur
echo La compilation, les tests ou le chargement de la grille ont echoue.
exit /b 1
