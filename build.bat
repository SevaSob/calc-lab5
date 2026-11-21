@echo off
setlocal EnableExtensions

set "ROOT=%~dp0"
set "BUILD=%ROOT%build"
set "CMAKE=cmake"
set "CTEST=ctest"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALLDIR=%%i"
)

if defined VSINSTALLDIR (
    if exist "%VSINSTALLDIR%\VC\Auxiliary\Build\vcvars64.bat" call "%VSINSTALLDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul
    if exist "%VSINSTALLDIR%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" (
        set "CMAKE=%VSINSTALLDIR%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
        set "CTEST=%VSINSTALLDIR%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\ctest.exe"
    )
)

"%CMAKE%" -S "%ROOT%." -B "%BUILD%" -G "Visual Studio 17 2022" -A x64
if errorlevel 1 goto :fail

"%CMAKE%" --build "%BUILD%" --config Release
if errorlevel 1 goto :fail

"%CTEST%" --test-dir "%BUILD%" -C Release --output-on-failure
if errorlevel 1 goto :fail

echo.
echo Build and tests passed.
exit /b 0

:fail
echo.
echo Build failed.
exit /b 1
