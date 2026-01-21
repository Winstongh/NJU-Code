@echo off
chcp 65001 >nul
cd /d "%~dp0"
start index.html
echo 游戏已在浏览器中打开！
timeout /t 2 >nul
