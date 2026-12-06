# ==============================================================================
#  FOUNDRY - COVERAGE REPORT
# ==============================================================================
#  Description: Generates a local HTML coverage report using LLVM source-based
#               instrumentation.
#
#  Usage:       ./tools/coverage.ps1 [-Configure] [-NoOpen] [-BuildDir <path>]
#
#  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
#  See LICENSE file in the project root for full license text.
# ==============================================================================

[CmdletBinding()]
param(
    [string]$BuildDir = "build/dev-coverage",
    [switch]$Configure,
    [switch]$NoOpen
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

function Fail {
    param([string[]]$Lines)
    Write-Host ""
    Write-Host "[ERROR] $($Lines[0])" -ForegroundColor Red
    for ($i = 1; $i -lt $Lines.Count; $i++) {
        Write-Host "        $($Lines[$i])" -ForegroundColor Gray
    }
    Write-Host ""
    exit 1
}

# --- Resolve repository root by locating root CMakeLists.txt ---

$repoRoot = $null
if (Test-Path (Join-Path $PSScriptRoot "CMakeLists.txt")) {
    $repoRoot = (Resolve-Path $PSScriptRoot).Path
}
elseif (Test-Path (Join-Path $PSScriptRoot "../CMakeLists.txt")) {
    $repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
}

if (-not $repoRoot) {
    Fail @(
        "Could not locate root CMakeLists.txt starting from '$PSScriptRoot'.",
        "Make sure coverage.ps1 is located in the project root or inside tools\."
    )
}

$buildPath = [System.IO.Path]::GetFullPath((Join-Path $repoRoot $BuildDir))
$cacheFile = Join-Path $buildPath "CMakeCache.txt"
$profDir   = Join-Path $buildPath "profiles"
$profdata  = Join-Path $buildPath "default.profdata"
$reportDir = Join-Path $buildPath "coverage-report"

# --- Pre-flight checks ---

foreach ($tool in @("cmake", "ctest", "llvm-profdata", "llvm-cov")) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
        Fail @(
            "Required tool '$tool' was not found in PATH.",
            "Ensure LLVM and CMake tools are installed and available in your terminal."
        )
    }
}

$hasNinja = [bool](Get-Command "ninja" -ErrorAction SilentlyContinue)
$hasClang = [bool](Get-Command "clang++" -ErrorAction SilentlyContinue)

if ($hasNinja -and $hasClang) {
    $configureArgs = @("-S", $repoRoot, "-B", $buildPath, "-G", "Ninja", "-DCMAKE_CXX_COMPILER=clang++", "-DCMAKE_BUILD_TYPE=Debug", "-DFOUNDRY_ENABLE_COVERAGE=ON")
    $configureHint = "cmake -S . -B $BuildDir -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug -DFOUNDRY_ENABLE_COVERAGE=ON"
}
else {
    $configureArgs = @("-S", $repoRoot, "-B", $buildPath, "-T", "ClangCL", "-DFOUNDRY_ENABLE_COVERAGE=ON")
    $configureHint = "cmake -S . -B $BuildDir -T ClangCL -DFOUNDRY_ENABLE_COVERAGE=ON"
}

# --- Optional: Configure & Build ---

if ($Configure) {
    if (Test-Path $cacheFile) {
        if (Select-String -Path $cacheFile -Pattern "CMAKE_CXX_COMPILER_ID:STRING=MSVC" -Quiet) {
            Remove-Item -Force -Recurse $buildPath
        }
    }

    Write-Host "`n[0/3] Configuring and building coverage target..." -ForegroundColor Cyan
    & cmake @configureArgs
    if ($LASTEXITCODE -ne 0) {
        Fail @("CMake configuration failed (exit code $LASTEXITCODE).")
    }

    cmake --build $buildPath --config Debug
    if ($LASTEXITCODE -ne 0) {
        Fail @("CMake build failed (exit code $LASTEXITCODE).")
    }
}

if (-not (Test-Path $buildPath) -or -not (Test-Path $cacheFile)) {
    Fail @(
        "Build directory not configured at '$buildPath'.",
        "Run with -Configure, or execute manually:",
        "  $configureHint",
        "  cmake --build $BuildDir --config Debug"
    )
}

if (-not (Select-String -Path $cacheFile -Pattern "FOUNDRY_ENABLE_COVERAGE:BOOL=ON" -Quiet)) {
    Fail @(
        "FOUNDRY_ENABLE_COVERAGE is not enabled in '$buildPath'.",
        "Reconfigure the build directory with:",
        "  $configureHint"
    )
}

$binaryCandidates = @(
    (Join-Path $buildPath "bin/foundry_tests.exe"),
    (Join-Path $buildPath "bin/Debug/foundry_tests.exe")
)
$binary = $binaryCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1

if (-not $binary) {
    Fail @(
        "Test binary not found in '$buildPath\bin'.",
        "Build the project first with:",
        "  cmake --build $BuildDir --config Debug"
    )
}

# --- Clean previous artifacts ---

Remove-Item -Force -Recurse -ErrorAction SilentlyContinue $profDir, $reportDir
Remove-Item -Force -ErrorAction SilentlyContinue $profdata
New-Item -ItemType Directory -Force -Path $profDir | Out-Null

# --- 1. Run test suite ---

Write-Host "`n[1/3] Running tests..." -ForegroundColor Cyan

# Use %p (PID) so parallel tests or multiple test binaries never overwrite each other
$env:LLVM_PROFILE_FILE = Join-Path $profDir "default-%p.profraw"
try {
    ctest --test-dir $buildPath -C Debug --output-on-failure
    $ctestExit = $LASTEXITCODE
}
finally {
    Remove-Item Env:\LLVM_PROFILE_FILE -ErrorAction SilentlyContinue
}

if ($ctestExit -ne 0) {
    Fail @("CTest failed (exit code $ctestExit). Fix failing tests before generating coverage.")
}

$rawProfiles = @(Get-ChildItem -Path $profDir -Filter "*.profraw")
if ($rawProfiles.Count -eq 0) {
    Fail @(
        "No .profraw files were generated in '$profDir'.",
        "Verify the binary was compiled with -fprofile-instr-generate -fcoverage-mapping."
    )
}

# --- 2. Merge profile data ---

Write-Host "`n[2/3] Merging $($rawProfiles.Count) profile(s)..." -ForegroundColor Cyan
llvm-profdata merge -sparse @($rawProfiles.FullName) -o $profdata
if ($LASTEXITCODE -ne 0) {
    Fail @("llvm-profdata merge failed (exit code $LASTEXITCODE).")
}

# --- 3. Generate summary & HTML report ---

Write-Host "`n[3/3] Generating coverage report..." -ForegroundColor Cyan

# Exclude external dependencies, build artifacts, and unit tests themselves
$ignoreRegex = "(build|_deps|googletest|gtest|tests)[\\/]"

llvm-cov report $binary `
    "-instr-profile=$profdata" `
    "-ignore-filename-regex=$ignoreRegex"

if ($LASTEXITCODE -ne 0) {
    Fail @("llvm-cov report failed (exit code $LASTEXITCODE).")
}

llvm-cov show $binary `
    "-instr-profile=$profdata" `
    "-ignore-filename-regex=$ignoreRegex" `
    "-show-line-counts-or-regions" `
    "-format=html" `
    "-output-dir=$reportDir"

if ($LASTEXITCODE -ne 0) {
    Fail @("llvm-cov show failed (exit code $LASTEXITCODE).")
}

$indexHtml = Join-Path $reportDir "index.html"
Write-Host "`nCoverage report generated at: $indexHtml" -ForegroundColor Green

if (-not $NoOpen) {
    Start-Process $indexHtml
}
