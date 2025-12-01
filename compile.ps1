# Script de compilation pour le projet Bibliothèque
Write-Host "Compilation du projet..." -ForegroundColor Cyan

# Créer le dossier build s'il n'existe pas
if (-not (Test-Path build)) {
    New-Item -ItemType Directory -Path build | Out-Null
}

# Ajouter MSYS2 GCC au PATH
$env:Path = "C:\msys64\mingw64\bin;$env:Path"

# Compiler avec MSYS2 GCC
gcc -o build\library_manager.exe `
    main.c src\db.c src\books.c src\users.c src\borrow.c src\ui.c `
    -Iinclude `
    -IC:\msys64\mingw64\include `
    -LC:\msys64\mingw64\lib `
    -lpq -lws2_32 -lsecur32

if ($LASTEXITCODE -eq 0) {
    Write-Host "`nCompilation reussie!" -ForegroundColor Green
    Write-Host "Lancement du programme dans un nouveau terminal...`n" -ForegroundColor Yellow
    Start-Process -FilePath "cmd.exe" -ArgumentList "/c", "cd /d `"$PWD`" && .\build\library_manager.exe && pause"
} else {
    Write-Host "`nEchec de la compilation!" -ForegroundColor Red
}
