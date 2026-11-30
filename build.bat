@echo off
cd /d "%~dp0"

if exist "C:\msys64\mingw64\bin\g++.exe" (
    set "PATH=C:\msys64\mingw64\bin;%PATH%"
)

where g++ >nul 2>&1

if errorlevel 1 (
    echo Prekladac g++ nebyl nalezen.
    pause
    exit /b 1
)

g++ -Wall -Wextra -g *.cpp -o main.exe -I./SDL/include -L./SDL/lib -lSDL3

if errorlevel 1 (
    echo Kompilace selhala.
) else (
    echo Kompilace byla uspesna.
)

pause