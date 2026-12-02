@echo off
setlocal
rem Usage: build.bat [all^|clean^|rebuild^|run]
set "TARGET=%~1"
if "%TARGET%"=="" set "TARGET=all"

powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0build.ps1" -Target %TARGET%
if errorlevel 1 (
    echo Build failed.
    pause
    exit /b 1
)
echo Build succeeded.
endlocal
