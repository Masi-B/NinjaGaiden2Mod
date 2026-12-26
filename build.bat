@echo off
setlocal

for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
    set "VS_PATH=%%i"
)

if not defined VS_PATH (
    echo [ERROR] Visual Studio C++ x64 build tools not found.
    pause
    exit /b 1
)

call "%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat" >nul

if not exist build mkdir build

echo [INFO] Compiling version.dll for NINJA GAIDEN 2 Black v1.0.7.0...
cl.exe /nologo /O2 /MT /LD /EHsc dllmain.cpp /Fe:build\version.dll /Fo:build\dllmain.obj /link user32.lib psapi.lib

if %errorlevel% neq 0 (
    echo [ERROR] Build failed.
    pause
    exit /b 1
)

echo [SUCCESS] Built build\version.dll
pause