.PHONY: all run console debug test clean

all:
    powershell -NoProfile -ExecutionPolicy Bypass -File scripts/build.ps1

run: all
    ./build/NavalZero.exe

console:
    powershell -NoProfile -ExecutionPolicy Bypass -File scripts/build.ps1 -Modo console

debug:
    powershell -NoProfile -ExecutionPolicy Bypass -File scripts/build.ps1 -Modo debug

test:
    powershell -NoProfile -ExecutionPolicy Bypass -File scripts/test.ps1

clean:
    powershell -NoProfile -Command "if (Test-Path build) { Remove-Item build -Recurse -Force }"