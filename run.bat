@echo off
setlocal
set "FLYCAST=C:\flycast\flycast.exe"
set "ELF=%~dp0build\arch_exit_sample.elf"

if not exist "%ELF%" (
    echo ELF not found. Building...
    powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0build.ps1"
    if errorlevel 1 (
        echo Build failed.
        pause
        exit /b 1
    )
)

if not exist "%FLYCAST%" (
    echo Flycast not found: %FLYCAST%
    pause
    exit /b 1
)

start "" /D "C:\flycast" "%FLYCAST%" "%ELF%"
endlocal
