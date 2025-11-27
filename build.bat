@echo off
echo Compiling project...

set SRC=%~dp0src
set INCLUDE=%~dp0include
set OUT=%~dp0bank.exe

gcc "%SRC%\main.c" "%SRC%\onboarding.c" "%SRC%\profile.c" "%SRC%\security.c" -I"%INCLUDE%" -o "%OUT%"

if %errorlevel% neq 0 (
    echo ❌ Build failed.
) else (
    echo ✅ Build successful!
)

echo Run bank.exe to start the program.
pause
 