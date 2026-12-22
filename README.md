<div align="center">

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/foundry-banner-dark.svg">
  <img src="docs/images/foundry-banner-light.svg" alt="Foundry: small, self-contained C++17 utilities" width="520">
</picture>

[![C++17](https://img.shields.io/badge/C%2B%2B-17-ea580c?style=flat&logo=cplusplus&logoColor=white&labelColor=1e293b)](https://isocpp.org/)
[![Version](https://img.shields.io/github/v/release/DMsuDev/foundry?style=flat&label=Version&color=ea580c&labelColor=1e293b)](https://github.com/DMsuDev/foundry/releases/latest)
[![Coverage](https://img.shields.io/codecov/c/github/DMsuDev/foundry?style=flat&label=Coverage&labelColor=1e293b)](https://codecov.io/gh/DMsuDev/foundry)
[![License MIT](https://img.shields.io/github/license/DMsuDev/foundry?style=flat&label=License&color=ea580c&labelColor=1e293b)](LICENSE)
![Platforms](https://img.shields.io/badge/Platforms-Linux%20%7C%20macOS%20%7C%20Windows%20%7C%20WebAssembly-475569?style=flat&labelColor=1e293b)

[Features](#features) &nbsp;|&nbsp; [CMake integration](#cmake-integration) &nbsp;|&nbsp; [Other projects](#other-projects)

</div>

Foundry is a collection of small C++17 utilities for Linux, macOS, Windows and WebAssembly (Emscripten). Each one can be used on its own. Most are header-only; the rest need the compiled library.

The library depends only on the C++ standard library and the platform's own APIs. It builds with CMake as a static or shared library, and the repository includes unit tests and short examples.

<p align="center">
  <picture>
    <source media="(max-width: 600px)" srcset="docs/images/foundry-workbench-mobile.svg">
    <img src="docs/images/foundry-workbench.svg" alt="Terminal demo of Scope Guard, Result, Flags and SemanticVersion with their output" width="800">
  </picture>
</p>

## Features

### Memory

- **Scope Guard**: runs cleanup code on scope exit, early return or exception. [Example](examples/memory/scope_guard_example.cpp)
- **Run Once / Run At Exit**: runs code once per call site, or registers lambdas with `atexit` in LIFO order. [Example](examples/memory/run_once_example.cpp)

### Types

- **Flags**: a bitmask container for `enum class` values that rejects mixed enums at compile time. Enable it with `FOUNDRY_ENABLE_FLAGS(E)` next to the enum. [Example](examples/types/flags_example.cpp)
- **Result**: `Result<T, E>` returns a value or an error without exceptions, with chaining. [Example](examples/types/result_example.cpp)
- **Semantic Version**: parses and compares Semantic Versioning strings. [Example](examples/types/semver_example.cpp)

### Platform

- **Platform Paths**: finds the working directory, executable path and temp directory as `std::filesystem::path`. [Example](examples/platform/paths_example.cpp)

### Version

`foundry/version.h` provides Foundry's own version as `foundry::version::current`, plus the `FOUNDRY_VERSION_MAJOR`, `FOUNDRY_VERSION_MINOR`, `FOUNDRY_VERSION_PATCH` and `FOUNDRY_VERSION_STRING` macros for preprocessor checks.

## CMake Integration

Link against the `Foundry::Foundry` target using `FetchContent` or a local subdirectory:

```cmake
include(FetchContent)

FetchContent_Declare(
  foundry
  GIT_REPOSITORY https://github.com/DMsuDev/foundry.git
  GIT_TAG        v0.8.0
  GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(foundry)
target_link_libraries(my_app PRIVATE Foundry::Foundry)
```

Alternatively, if you vendor the repository locally:

```cmake
add_subdirectory(vendor/foundry)
target_link_libraries(my_app PRIVATE Foundry::Foundry)
```

### WebAssembly (Emscripten)

Configure and build Foundry as a static library using Emscripten's CMake toolchain wrapper:

```sh
emcmake cmake -S . -B build-emscripten -DBUILD_SHARED_LIBS=OFF
cmake --build build-emscripten
```

## Other Projects

More C++ from the same workshop:

<table>
  <tr>
    <td width="45%" align="center" valign="middle">
      <a href="https://github.com/DMsuDev/vigil">
        <img src="https://repository-images.githubusercontent.com/1308181994/160f5256-0099-4bdc-94cd-b0ebb888c22a" alt="Vigil social preview" width="100%">
      </a>
    </td>
    <td width="55%" valign="middle">
      <b>Vigil</b><br>
      <em>Keep watch over your C++</em><br><br>
      A crash rarely explains itself. Vigil keeps a record of what your program was doing: structured logs, assertions and scoped timers while it runs, and a report with a stack trace if a fatal signal stops it. Written in C++17 on top of <code>spdlog</code>.<br><br>
      <a href="https://github.com/DMsuDev/vigil"><strong>View repository</strong></a>
    </td>
  </tr>
  <tr>
    <td width="45%" align="center" valign="middle">
      <a href="https://github.com/DMsuDev/sortrace">
        <img src="https://repository-images.githubusercontent.com/1447721397/399ca096-325d-40b9-9196-12b8d096573a" alt="Sortrace social preview" width="100%">
      </a>
    </td>
    <td width="55%" valign="middle">
      <b>Sortrace</b><br>
      <em>A rewind button for sorting algorithms</em><br><br>
      Sortrace runs an algorithm once and captures every comparison, swap, write and mark along the way. From there the run is yours to replay: step forwards, go back to the swap you missed, and draw it as bars, a heatmap or anything you come up with. Header-only, written in C++23.<br><br>
      <a href="https://github.com/DMsuDev/sortrace"><strong>View repository</strong></a> &nbsp;|&nbsp; <a href="https://dmsudev.github.io/sortrace/"><strong>Live demo</strong></a>
    </td>
  </tr>
</table>

## License

Foundry is released under the MIT License. See [`LICENSE`](LICENSE).
