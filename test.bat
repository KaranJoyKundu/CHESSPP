@echo off
cd /d "%~dp0"
chcp 65001 >nul
if not exist build mkdir build
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests\perft_test.cpp src\ChessPiece.cpp src\Move.cpp src\Board.cpp -o build\perft_test.exe
if errorlevel 1 exit /b 1
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests\integration_test.cpp src\ChessPiece.cpp src\Move.cpp src\Board.cpp src\Game.cpp src\SaveManager.cpp src\PgnImporter.cpp src\Scoreboard.cpp -o build\integration_test.exe
if errorlevel 1 exit /b 1
build\perft_test.exe
if errorlevel 1 exit /b 1
build\integration_test.exe
