# NAVAL ZERO - Compatibility build launcher

param(
    [ValidateSet("graphics", "console", "debug")]
    [string]$Modo = "graphics"
)

$ErrorActionPreference = "Stop"

& "$PSScriptRoot/scripts/build.ps1" -Modo $Modo

exit $LASTEXITCODE