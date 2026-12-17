# NAVAL ZERO - Compatibility test launcher

$ErrorActionPreference = "Stop"

& "$PSScriptRoot/scripts/test.ps1"

exit $LASTEXITCODE