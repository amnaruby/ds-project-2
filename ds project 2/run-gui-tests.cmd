@echo off
setlocal
cd /d "%~dp0"
msbuild "..\ds project 2.slnx" /p:Configuration=Debug /p:Platform=x64 /p:GameSmoke=true /p:NoPdbServer=true /p:OutDir=localbuild\ui\bin\ /p:IntDir=localbuild\ui\obj\ /v:q
if errorlevel 1 exit /b 1
set "sandbox=%CD%\localbuild\%RANDOM%-%RANDOM%\isolated-smoke"
set "testgame=localbuild\ui\bin\ds project 2.exe"
"%testgame%" first "%sandbox%"
if errorlevel 1 exit /b 1
"%testgame%" second "%sandbox%"
exit /b %errorlevel%
