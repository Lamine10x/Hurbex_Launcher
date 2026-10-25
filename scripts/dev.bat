@echo off
rem Ouvre une console prête pour compiler Hurbex :
rem   - compilateur Visual Studio en 64 bits (x64)
rem   - VCPKG_ROOT sur C:\dev\vcpkg (le vcpkg fourni par Visual Studio est ignoré)
rem   - dossier courant = le projet
rem Utilisation : double-clic sur scripts\dev.bat

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
    echo Compilateur C++ introuvable. Lance scripts\setup.ps1.
    pause
    exit /b 1
)
call "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul
if not defined HURBEX_VCPKG set "HURBEX_VCPKG=C:\dev\vcpkg"
set "VCPKG_ROOT=%HURBEX_VCPKG%"
cd /d "%~dp0.."
echo.
echo  Hurbex - console de developpement (x64)
echo  VCPKG_ROOT = %VCPKG_ROOT%
echo.
echo  cmake --preset debug ^&^& cmake --build --preset debug
echo  ctest --preset debug
echo.
cmd /k
