@echo off
setlocal enabledelayedexpansion
if not exist config.bat (echo config.bat belum ada. Salin config.example.bat menjadi config.bat lalu sesuaikan path-nya. & exit /b 1)
call config.bat
set SRC=
for %%f in (source_code\*.cpp) do set SRC=!SRC! "%%f"
"%GPP%" -std=c++14 %SRC% -o bin\SimulasiBilliard.exe -I "%SFML%/include" -L "%SFML%/lib" -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio