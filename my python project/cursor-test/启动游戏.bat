@echo off
chcp 65001 >nul
echo ====================================
echo   坦克大战 - 沙漠战场
echo ====================================
echo.
echo 正在启动游戏服务器...
echo.
echo 游戏将在浏览器中自动打开
echo 如果没有自动打开，请手动访问：
echo http://localhost:8000
echo.
echo 按 Ctrl+C 可以停止服务器
echo.
echo ====================================
echo.

cd /d "%~dp0"

REM 尝试使用 Python 3
python --version >nul 2>&1
if %errorlevel% == 0 (
    echo 使用 Python 启动服务器...
    start http://localhost:8000
    python -m http.server 8000
    goto :end
)

REM 尝试使用 Python 2
python2 --version >nul 2>&1
if %errorlevel% == 0 (
    echo 使用 Python 2 启动服务器...
    start http://localhost:8000
    python2 -m SimpleHTTPServer 8000
    goto :end
)

REM 如果没有 Python，直接打开文件
echo 未检测到 Python，直接打开游戏文件...
start index.html
goto :end

:end
pause
