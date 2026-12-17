@echo off
title DSA Visual Lab - C++ backend
cd /d "%~dp0"
start "" cmd /c "timeout /t 2 >nul & start http://localhost:8080"
server.exe
pause
