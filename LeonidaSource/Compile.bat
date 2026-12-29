@echo off
rem ================================================================
rem  Leonida Menu, PS5 compiler. Double-click it: it builds the finished ELF.
rem  Everything it needs is in this folder (toolchain), nothing has to be installed.
rem ================================================================
setlocal EnableExtensions EnableDelayedExpansion
cd /d "%~dp0"

rem ================================================================
rem  THE VERSION OF THE MENU. Change it here, save, compile.
rem  Letters, digits, dots, - and _. No spaces. It goes into the name of the finished file;
rem  the text inside of the menu stays as it is in the source.
rem ================================================================
set "MENU_VERSION=0.8"
rem -----------------------------------------------------------------

rem ================================================================
rem  THE FIRMWARES this build is for. One file runs on all of them:
rem  the loader finds the firmware of the console by itself.
rem ================================================================
set "FIRMWARES=13.60 14.00 14.10 14.20 14.22 14.23 14.40 14.42"
rem -----------------------------------------------------------------

title Leonida Menu - PS5 Compiler

rem ================================================================ settings
set "TOOLS=%~dp0toolchain"
set "PY=%TOOLS%\python\python.exe"
set "FILE=LeonidaLoader_v%MENU_VERSION%.elf"
set "OUT=Compiled Outputs\PS5-13.60-to-14.42\Release"
set "ASK=1"
if /i "%~1"=="--noninteractive" set "ASK="
if not exist logs mkdir logs

rem ================================================================ colors
set "O="& set "G="& set "R="& set "D="& set "N="
if not defined NO_COLOR for /f %%E in ('echo prompt $E^| cmd') do (
    set "O=%%E[38;2;255;140;0m"
    set "G=%%E[92m"
    set "R=%%E[91m"
    set "D=%%E[90m"
    set "N=%%E[0m"
)

rem ================================================================ screen
echo.
echo  !O!======================================================================!N!
echo    !O!LEONIDA MENU!N!   PS5 compiler, Release build
echo  !O!======================================================================!N!
echo    Menu version   %MENU_VERSION%
echo    Game           GTA VI 01.002.001 and 01.003.001, one file for both
echo    Firmware       %FIRMWARES%
echo.

rem ================================================================ check the tools
set "STAGE=check the tools"
set "MISSING="
for %%F in ("python\python.exe" "llvm\bin\clang.exe" "llvm\bin\ld.lld.exe" "ps5-payload-sdk\target\include\stdio.h") do if not exist "%TOOLS%\%%~F" set "MISSING=!MISSING! %%~F"
if defined MISSING (
    echo    !R!Missing in the folder toolchain:!N!!MISSING!
    goto failed
)

rem ================================================================ build
set "STAGE=compile and link"
echo  !D!Compiling all C files, both menus, GoodLoader and the loader...!N!
"%PY%" -E -s -B tools\build.py > logs\build-ps5.txt 2>&1
set "ENDED=!errorlevel!"
type logs\build-ps5.txt
if not "!ENDED!"=="0" goto failed

set "STAGE=copy the finished file"
if not exist "%OUT%" mkdir "%OUT%"
copy /y LeonidaLoader_v0.8.elf "%OUT%\%FILE%" >nul
if errorlevel 1 goto failed

set "SAME="
findstr /r /c:"LeonidaLoader_v0.8.elf .*byte for byte the original" logs\build-ps5.txt >nul && set "SAME=1"
set "HASH="
for /f "skip=1 delims=" %%H in ('certutil -hashfile "%OUT%\%FILE%" SHA256') do if not defined HASH set "HASH=%%H"

echo.
echo  !O!======================================================================!N!
echo    !G!PASS!N!  Built. Not run on the console yet.
echo.
echo    File        %OUT%\%FILE%
echo    SHA-256     !HASH!
if defined SAME (echo    Compared    !G!byte for byte the original!N!) else echo    Compared    !R!not the original any more!N!: the menu checks its own code and may refuse to work.
echo.
echo    Next: send it to your PS5 like any other payload, port 9021.
echo  !O!======================================================================!N!
set "CODE=0"
goto finish

:failed
echo.
echo  !O!======================================================================!N!
echo    !R!FAIL!N!  Stopped at: !STAGE!. The last good file was kept.
echo    Details: logs\build-ps5.txt
echo  !O!======================================================================!N!
set "CODE=1"

:finish
if defined ASK (
    echo.
    echo  Press any key to close this window.
    pause >nul
)
exit /b %CODE%
