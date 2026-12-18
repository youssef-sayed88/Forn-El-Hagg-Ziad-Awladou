@echo off
setlocal

if not exist "build\CMakeCache.txt" (
    cmake -S . -B build -G "MinGW Makefiles" -DBUILD_TESTING=ON
) else (
    cmake -S . -B build -DBUILD_TESTING=ON
)
if errorlevel 1 exit /b 1

cmake --build build --config Release
if errorlevel 1 exit /b 1

ctest --test-dir build -C Release --output-on-failure
endlocal
