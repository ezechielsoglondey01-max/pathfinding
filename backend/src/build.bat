@echo off
echo Building Pathfinding Server...
g++ -std=c++17 -Wall -O2 main.cpp pathfinding.cpp -o pathfinding_server.exe -lws2_32
if %ERRORLEVEL% EQU 0 (
    echo Build successful! Run with: pathfinding_server.exe
) else (
    echo Build failed!
)
pause
