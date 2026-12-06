@echo off
setlocal EnableDelayedExpansion

:: ==============================================================================
::  FOUNDRY - COVERAGE REPORT
:: ==============================================================================
::  Description: Generates a local HTML coverage report using LLVM source-based
::               instrumentation.
::
::  Usage:       tools\coverage.bat [--configure] [--no-open]
::
::  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
::  See LICENSE file in the project root for full license text.
:: ==============================================================================

set "CONFIGURE=0"
set "NO_OPEN=0"
set "BUILD_REL=build\dev-coverage"

:parse_args
if "%~1"=="" goto :args_done
if /I "%~1"=="--configure" (
    set "CONFIGURE=1"
    shift
    goto :parse_args
)
if /I "%~1"=="-Configure" (
    set "CONFIGURE=1"
    shift
    goto :parse_args
)
if /I "%~1"=="--no-open" (
    set "NO_OPEN=1"
    shift
    goto :parse_args
)
if /I "%~1"=="-NoOpen" (
    set "NO_OPEN=1"
    shift
    goto :parse_args
)
echo.
echo [ERROR] Unknown argument: %~1
echo         Usage: tools\coverage.bat [--configure] [--no-open]
echo.
exit /b 1

:args_done

:: --- Resolve repository root by locating root CMakeLists.txt ---

set "REPO_ROOT="
if exist "%~dp0CMakeLists.txt" (
    for %%I in ("%~dp0.") do set "REPO_ROOT=%%~fI"
) else if exist "%~dp0..\CMakeLists.txt" (
    for %%I in ("%~dp0..") do set "REPO_ROOT=%%~fI"
)

if "%REPO_ROOT%"=="" (
    echo.
    echo [ERROR] Could not locate root CMakeLists.txt starting from '%~dp0'.
    echo         Make sure coverage.bat is located in the project root or inside tools\.
    echo.
    exit /b 1
)

set "BUILD_DIR=%REPO_ROOT%\%BUILD_REL%"
set "CACHE_FILE=%BUILD_DIR%\CMakeCache.txt"
set "PROF_DIR=%BUILD_DIR%\profiles"
set "PROFDATA=%BUILD_DIR%\default.profdata"
set "REPORT_DIR=%BUILD_DIR%\coverage-report"

:: --- Pre-flight tool checks ---

for %%T in (cmake ctest llvm-profdata llvm-cov) do (
    where %%T >nul 2>&1
    if errorlevel 1 (
        echo.
        echo [ERROR] Required tool '%%T' was not found in PATH.
        echo         Ensure LLVM and CMake tools are installed and available in your terminal.
        echo.
        exit /b 1
    )
)

:: --- Detect generator & compiler ---

set "HAS_NINJA=0"
set "HAS_CLANG=0"
where ninja >nul 2>&1 && set "HAS_NINJA=1"
where clang++ >nul 2>&1 && set "HAS_CLANG=1"

if "%HAS_NINJA%%HAS_CLANG%"=="11" (
    set "CMAKE_GEN_ARGS=-G Ninja -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug"
    set "CONFIGURE_HINT=cmake -S . -B %BUILD_REL% -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug -DFOUNDRY_ENABLE_COVERAGE=ON"
) else (
    set "CMAKE_GEN_ARGS=-T ClangCL"
    set "CONFIGURE_HINT=cmake -S . -B %BUILD_REL% -T ClangCL -DFOUNDRY_ENABLE_COVERAGE=ON"
)

:: --- Optional: Configure & Build ---

if "%CONFIGURE%"=="1" (
    if exist "%CACHE_FILE%" (
        findstr /C:"CMAKE_CXX_COMPILER_ID:STRING=MSVC" "%CACHE_FILE%" >nul 2>&1
        if not errorlevel 1 (
            rmdir /S /Q "%BUILD_DIR%"
        )
    )

    echo.
    echo [0/3] Configuring and building coverage target...
    cmake -S "%REPO_ROOT%" -B "%BUILD_DIR%" %CMAKE_GEN_ARGS% -DFOUNDRY_ENABLE_COVERAGE=ON
    if errorlevel 1 (
        echo.
        echo [ERROR] CMake configuration failed.
        echo.
        exit /b 1
    )

    cmake --build "%BUILD_DIR%" --config Debug
    if errorlevel 1 (
        echo.
        echo [ERROR] CMake build failed.
        echo.
        exit /b 1
    )
)

if not exist "%CACHE_FILE%" (
    echo.
    echo [ERROR] Build directory not configured at '%BUILD_DIR%'.
    echo         Run with --configure, or execute manually:
    echo           %CONFIGURE_HINT%
    echo           cmake --build %BUILD_REL% --config Debug
    echo.
    exit /b 1
)

findstr /C:"FOUNDRY_ENABLE_COVERAGE:BOOL=ON" "%CACHE_FILE%" >nul 2>&1
if errorlevel 1 (
    echo.
    echo [ERROR] FOUNDRY_ENABLE_COVERAGE is not enabled in '%BUILD_DIR%'.
    echo         Reconfigure the build directory with:
    echo           %CONFIGURE_HINT%
    echo.
    exit /b 1
)

set "BINARY="
if exist "%BUILD_DIR%\bin\foundry_tests.exe" set "BINARY=%BUILD_DIR%\bin\foundry_tests.exe"
if exist "%BUILD_DIR%\bin\Debug\foundry_tests.exe" set "BINARY=%BUILD_DIR%\bin\Debug\foundry_tests.exe"

if "%BINARY%"=="" (
    echo.
    echo [ERROR] Test binary not found in '%BUILD_DIR%\bin'.
    echo         Build the project first with:
    echo           cmake --build %BUILD_REL% --config Debug
    echo.
    exit /b 1
)

:: --- Clean previous artifacts ---

if exist "%PROF_DIR%" rmdir /S /Q "%PROF_DIR%"
if exist "%REPORT_DIR%" rmdir /S /Q "%REPORT_DIR%"
if exist "%PROFDATA%" del /F /Q "%PROFDATA%"
mkdir "%PROF_DIR%"

:: --- 1. Run test suite ---

echo.
echo [1/3] Running tests...

set "LLVM_PROFILE_FILE=%PROF_DIR%\default-%%p.profraw"
ctest --test-dir "%BUILD_DIR%" -C Debug --output-on-failure
set "CTEST_EXIT=%ERRORLEVEL%"
set "LLVM_PROFILE_FILE="

if not "%CTEST_EXIT%"=="0" (
    echo.
    echo [ERROR] CTest failed ^(exit code %CTEST_EXIT%^). Fix failing tests before generating coverage.
    echo.
    exit /b %CTEST_EXIT%
)

dir /B "%PROF_DIR%\*.profraw" >nul 2>&1
if errorlevel 1 (
    echo.
    echo [ERROR] No .profraw files were generated in '%PROF_DIR%'.
    echo         Verify the binary was compiled with -fprofile-instr-generate -fcoverage-mapping.
    echo.
    exit /b 1
)

:: --- 2. Merge profile data ---

echo.
echo [2/3] Merging profile data...
llvm-profdata merge -sparse "%PROF_DIR%\*.profraw" -o "%PROFDATA%"
if errorlevel 1 (
    echo.
    echo [ERROR] llvm-profdata merge failed.
    echo.
    exit /b 1
)

:: --- 3. Generate summary & HTML report ---

echo.
echo [3/3] Generating coverage report...

set "IGNORE_REGEX=(build|_deps|googletest|gtest|tests)[\\/]"

llvm-cov report "%BINARY%" ^
    -instr-profile="%PROFDATA%" ^
    -ignore-filename-regex="%IGNORE_REGEX%"
if errorlevel 1 (
    echo.
    echo [ERROR] llvm-cov report failed.
    echo.
    exit /b 1
)

llvm-cov show "%BINARY%" ^
    -instr-profile="%PROFDATA%" ^
    -ignore-filename-regex="%IGNORE_REGEX%" ^
    -show-line-counts-or-regions ^
    -format=html ^
    -output-dir="%REPORT_DIR%"
if errorlevel 1 (
    echo.
    echo [ERROR] llvm-cov show failed.
    echo.
    exit /b 1
)

set "INDEX_HTML=%REPORT_DIR%\index.html"
echo.
echo Coverage report generated at: %INDEX_HTML%

if "%NO_OPEN%"=="0" (
    start "" "%INDEX_HTML%"
)

endlocal
exit /b 0
