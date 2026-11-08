@echo off
setlocal enabledelayedexpansion
set SRC=
for %%f in (source_code\*.cpp) do set SRC=!SRC! "%%f"
"C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" -std=c++14 %SRC% -o bin\SimulasiBilliard.exe -I C:/SFML-2.4.2/include -L C:/SFML-2.4.2/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio