@echo off
cd /d "%~dp0"
cmake -S . -B build
if errorlevel 1 goto fail
cmake --build build --config Release
if errorlevel 1 goto fail
if exist "build\Release\Hacker vs Firewall.exe" ("build\Release\Hacker vs Firewall.exe") else ("build\Hacker vs Firewall.exe")
pause
exit /b
:fail
echo Build failed. Install Visual Studio C++ tools and CMake.
pause
