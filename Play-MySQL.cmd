@echo off
setlocal
cd /d "%~dp0"
set PQ_DB=mysql
node backend\local.js play
if errorlevel 1 pause
