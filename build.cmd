@echo off
setlocal

echo [SonicForge] Checking environment...

:: Check for CMake
where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] CMake not found!
    echo Please install CMake from https://cmake.org/download/
    echo and ensure it is added to your PATH.
    goto :Fail
)

:: Check for Compiler (cl or gcc)
where cl >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo [INFO] Found MSVC Compiler (cl).
    set GENERATOR="Visual Studio 16 2019"
    goto :Build
)

where gcc >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo [INFO] Found GCC (MinGW).
    set GENERATOR="MinGW Makefiles"
    goto :Build
)

echo [ERROR] No suitable C compiler found (cl or gcc).
echo Please install Visual Studio with C++ support or MinGW.
goto :Fail

:Build
echo [INFO] Building with CMake...
if not exist build mkdir build
cd build
cmake ..
if %ERRORLEVEL% NEQ 0 goto :Fail

cmake --build . --config Release
if %ERRORLEVEL% NEQ 0 goto :Fail

echo [SUCCESS] Build complete!
goto :EOF

:Fail
echo [FAILED] Build failed or prerequisites missing.
exit /b 1
