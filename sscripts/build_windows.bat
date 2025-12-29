@echo off
setlocal EnableDelayedExpansion

:: Define the CMake project name here and pass it into CMake
:: This will become the CMake project() name and the ECS library name.
set "ProjectName=ecs"

:: Turn test mode on/off (ON builds test.exe, OFF disables it)
set "BUILD_TEST=ON"

if exist build (
    echo Build directory already exists.
    set /p choice="Do you want to delete and rebuild (Y/N)? "
    if /i "!choice!"=="Y" (
        rd /s /q build
        echo Build directory deleted.
    ) else (
        echo Aborting build process.
        exit /b 0
    )
)

if exist bin (
    echo Bin directory already exists.
    rd /s /q bin
    echo Bin directory deleted.
)

mkdir build
cd build

:: Configure CMake with the project name and test toggle
cmake .. -DECS_PROJECT_NAME=%ProjectName% -DBUILD_TEST=%BUILD_TEST%
if errorlevel 1 (
    echo Failed to generate build files with CMake.
    exit /b 1
)

:: Modifying .vcxproj working directory to fix debugging with Visual Studio.
for %%F in (*.vcxproj) do (
    echo Modifying %%F to set debugging working directory...
    powershell -Command "(Get-Content '%%F') -replace '<LocalDebuggerWorkingDirectory>.*</LocalDebuggerWorkingDirectory>', '<LocalDebuggerWorkingDirectory>$(ProjectDir)../bin/Debug</LocalDebuggerWorkingDirectory>' | Set-Content '%%F'"
    powershell -Command "(Get-Content '%%F') -replace '</PropertyGroup>', '<LocalDebuggerWorkingDirectory>$(ProjectDir)../bin/Debug</LocalDebuggerWorkingDirectory></PropertyGroup>' | Set-Content '%%F'"
)

:: Build Debug configuration
cmake --build . --config Debug
if errorlevel 1 (
    echo Failed to build Debug configuration.
    exit /b 1
)

:: Build Release configuration
cmake --build . --config Release
if errorlevel 1 (
    echo Failed to build Release configuration.
    exit /b 1
)

cd ..

call ./sscripts/run.bat

echo Build process completed.
