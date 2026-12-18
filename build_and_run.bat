@echo off
setlocal

if not exist "build\CMakeCache.txt" (
    cmake -S . -B build -G "MinGW Makefiles" -DBUILD_TESTING=ON
) else (
    cmake -S . -B build -DBUILD_TESTING=ON
)
if errorlevel 1 goto :error

cmake --build build --config Release
if errorlevel 1 goto :error

if exist "build\Release\BreadOvenSimulator.exe" (
    "build\Release\BreadOvenSimulator.exe"
) else (
    "build\BreadOvenSimulator.exe"
)
goto :end

:error
echo.
echo Build failed. Install MinGW-w64 (g++) and CMake, then try again.
exit /b 1

:end
endlocal
