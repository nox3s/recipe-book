@echo off
cd /d "%~dp0"

if not exist "build\Release\recipe_book.exe" (
    echo Project is not built.
    pause
    exit /b 1
)

"build\Release\recipe_book.exe"
pause