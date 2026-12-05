@echo off
cd /d "%~dp0"
chcp 65001 >nul
if not exist build\chesspp.exe call build.bat
if exist build\chesspp.exe build\chesspp.exe
