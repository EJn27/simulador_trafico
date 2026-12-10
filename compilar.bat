@echo off
setlocal
cd /d "%~dp0" || exit /b 1

rem Ajusta esta ruta si instalaste MSYS2 en otra carpeta.
set "TRAFICO_UCRT64=C:\msys64\ucrt64"

if not exist "%TRAFICO_UCRT64%\bin\g++.exe" (
    echo No se encontro g++ de MSYS2 UCRT64. Revisa TRAFICO_UCRT64 y la instalacion indicada en README.md.
    exit /b 1
)

if not exist "%TRAFICO_UCRT64%\include\SFML\Graphics.hpp" (
    echo No se encontro SFML. Instala mingw-w64-ucrt-x86_64-sfml como indica README.md.
    exit /b 1
)

set "PATH=%TRAFICO_UCRT64%\bin;%PATH%"
"%TRAFICO_UCRT64%\bin\g++.exe" -std=c++17 main.cpp -o Trafico.exe -lsfml-graphics -lsfml-window -lsfml-system
if errorlevel 1 (
    echo No se pudo compilar. Revisa los errores anteriores.
    exit /b 1
)

echo Compilacion terminada. Abriendo el avance...
".\Trafico.exe"
exit /b %errorlevel%
