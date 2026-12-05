@echo off
cd /d "%~dp0"
if not exist localbuild mkdir localbuild
pushd localbuild
cl /nologo /std:c++17 /EHsc /O2 /MP ..\backend\*.cpp ..\gameplay\*.cpp ..\tests\*.cpp ..\benchmarks\*.cpp /Fe:check.exe /link /INCREMENTAL:NO
if errorlevel 1 (popd & exit /b 1)
popd
localbuild\check.exe

