@echo off
setlocal
cd /d "%~dp0"
set PQ_DB=mysql
node backend\local.js web
if errorlevel 1 pause
