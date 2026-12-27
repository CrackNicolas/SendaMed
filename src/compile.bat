@echo off
cd /d "%~dp0"
g++ -std=gnu++11 -static -Wall -I. main.cpp data/*.cpp ui/*.cpp session/*.cpp office/*.cpp reception/*.cpp administration/*.cpp utils/*.cpp -o ..\Hospital_modular.exe
if errorlevel 1 (echo HUBO ERRORES) else (echo LISTO: Hospital_modular.exe)
pause
