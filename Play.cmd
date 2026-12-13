@echo off
cd /d "%~dp0"
node backend\local.js play
if errorlevel 1 pause
