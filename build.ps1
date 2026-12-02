[CmdletBinding()]
param(
    [ValidateSet('all', 'clean', 'rebuild', 'run')]
    [string]$Target = 'all',
    [string]$DreamSdkPath = 'C:\DreamSDK',
    [string]$FlycastPath = 'C:\flycast\flycast.exe'
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$bashPath = Join-Path $DreamSdkPath 'usr\bin\bash.exe'
if (-not (Test-Path -LiteralPath $bashPath)) {
    throw "DreamSDK Bash was not found: $bashPath"
}

$makeTarget = if ($Target -eq 'run') { 'all' } else { $Target }

# Pass the script path as an argument, never interpolate it into shell code.
$scriptPath = (Join-Path $PSScriptRoot 'scripts\build-dreamsdk.sh').Replace('\', '/')
& $bashPath --noprofile --norc $scriptPath $makeTarget
if ($LASTEXITCODE -ne 0) {
    throw "DreamSDK build failed with exit code $LASTEXITCODE"
}

if ($Target -eq 'run') {
    if (-not (Test-Path -LiteralPath $FlycastPath)) {
        throw "Flycast was not found: $FlycastPath"
    }
    $elf = Join-Path $PSScriptRoot 'build\arch_exit_sample.elf'
    Start-Process -FilePath $FlycastPath -ArgumentList "`"$elf`"" -WorkingDirectory (Split-Path $FlycastPath)
}
