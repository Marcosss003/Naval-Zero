param(
    [ValidateSet("graphics", "console", "debug")]
    [string]$Modo = "graphics"
)

$ErrorActionPreference = "Stop"

Set-Location (Split-Path $PSScriptRoot -Parent)

New-Item -ItemType Directory `
    -Force -Path "build" | Out-Null

$opciones = @(
    "-Wall",
    "-Wextra",
    "-Wpedantic",
    "-std=c17",
    "-Iinclude"
)

if ($Modo -eq "debug") {
    $opciones += @("-g", "-O0")
}
else {
    $opciones += "-O2"
}

$fuentes = @(
    Get-ChildItem "src/core" -Filter "*.c" -File |
        ForEach-Object { $_.FullName }
)

$fuentes += "src/ai/ia.c"

if ($Modo -eq "console") {

    $fuentes += @(
        Get-ChildItem "src/console" -Filter "*.c" -File |
            ForEach-Object { $_.FullName }
    )

    $salida = "build/NavalZero-Console.exe"

    $bibliotecas = @("-lm")
}
else {

    $fuentes += "tests/test_ventana.c"
    $fuentes += "src/ai/ia_grafica.c"

    foreach ($dir in @(
        "src/graphics",
        "src/ui",
        "src/effects"
    )) {

        $fuentes += @(
            Get-ChildItem $dir -Filter "*.c" -File |
                ForEach-Object { $_.FullName }
        )
    }

    $salida = "build/NavalZero.exe"

    $bibliotecas = @(
        "-lraylib",
        "-lopengl32",
        "-lgdi32",
        "-lwinmm",
        "-lm"
    )
}

foreach ($fuente in $fuentes) {

    if (-not (Test-Path -LiteralPath $fuente)) {
        throw "Archivo no encontrado: $fuente"
    }
}

& gcc.exe @opciones @fuentes -o $salida @bibliotecas

if ($LASTEXITCODE -ne 0) {
    throw "Error de compilacion."
}

Write-Host "COMPILACION CORRECTA: $salida" `
    -ForegroundColor Green