@echo off

:: Name of the test executable (built only if BUILD_TEST=ON in CMake)
set "ExeName=main"

set "currentDir=%~dp0"
set "sourceDir=%~dp0.."
set "targetDir=%sourceDir%\bin\Debug"

if not exist "%targetDir%" (
    echo Target directory %targetDir% does not exist.
    exit /b 1
)

if not exist "%targetDir%\%ExeName%.exe" (
    echo Executable %ExeName%.exe not found in %targetDir%.
    exit /b 1
)

cd "%targetDir%"

echo Running %ExeName%.exe...
"%ExeName%.exe"
if errorlevel 1 (
    echo Failed to run %ExeName%.exe.
    exit /b 1
) else (
    echo %ExeName%.exe ran successfully.
)

exit /b 0
