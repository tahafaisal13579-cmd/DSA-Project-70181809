@echo off
cd /d "%~dp0"
set PATH=C:\raylib\w64devkit\bin;%PATH%
echo Compiling the C++ backend... (about 1 minute)
g++ -std=c++17 -O2 -D_WIN32_WINNT=0x0A00 server.cpp -o server.exe -lws2_32 -static
if errorlevel 1 (
  echo BUILD FAILED - see the errors above.
  pause
  exit /b 1
)
echo Done! Now double-click run.bat
pause
