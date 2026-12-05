@echo off
cd /d "%~dp0"
chcp 65001 >nul
if not exist build mkdir build
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src\main.cpp src\App.cpp src\Renderer.cpp src\Terminal.cpp src\OOPConceptLab.cpp src\ChessPiece.cpp src\Move.cpp src\Board.cpp src\Game.cpp src\SaveManager.cpp src\PgnImporter.cpp src\Scoreboard.cpp -o build\chesspp.exe
if errorlevel 1 (
  echo.
  echo Build failed. Install MinGW-w64 and ensure g++ is in PATH.
  pause
  exit /b 1
)
echo.
echo Build successful. Run build\chesspp.exe  (or double-click run.bat)
pause
