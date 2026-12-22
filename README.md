<div align="center">

# F O U N D R Y

[![C++17](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=flat&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Coverage](https://codecov.io/gh/DMsuDev/foundry/graph/badge.svg)](https://codecov.io/gh/DMsuDev/foundry)
[![Version](https://img.shields.io/github/v/release/DMsuDev/foundry?style=flat&label=Version&color=purple)](https://github.com/DMsuDev/foundry/releases/latest)
[![License MIT](https://img.shields.io/github/license/DMsuDev/foundry?style=flat&label=License&logo=open-source-initiative&logoColor=white)](https://github.com/DMsuDev/foundry/blob/main/LICENSE)
![Platforms](https://img.shields.io/badge/Platforms-Linux%20%7C%20macOS%20%7C%20Windows%20%7C%20WebAssembly-654FF0?style=flat&logo=webassembly&logoColor=white)

</div>

**Foundry** is a cross-platform C++ utility library that collects small, self-contained tools commonly needed across projects, so they don't have to be rewritten each time. It focuses on a handful of dependency-light building blocks with clear, minimal APIs.

Built with **C++17** as its baseline standard, Foundry targets **Linux, macOS, Windows, and WebAssembly (Emscripten)**, and each utility can be adopted on its own without pulling in the rest of the library.

<p align="center">
  <picture>
    <source media="(max-width: 600px)" srcset="docs/images/foundry-workbench-mobile.svg">
    <img src="docs/images/foundry-workbench.svg" alt="Terminal demo of Scope Guard, Result, Flags and SemanticVersion with their output" width="800">
  </picture>
</p>

## Features

- **Scope Guard** - Cleanup code guaranteed to run on scope exit, early return, or exception. [`scope_guard_example.cpp`](examples/memory/scope_guard_example.cpp)
- **Run Once / Run At Exit** - One-shot execution per call site and lambda-based `atexit` registration with LIFO ordering. [`run_once_example.cpp`](examples/memory/run_once_example.cpp)
- **Flags** - Type-safe bitmask container for `enum class` values with compile-time mixing prevention. Enable it with `FOUNDRY_ENABLE_FLAGS(E)` next to the enum. [`flags_example.cpp`](examples/types/flags_example.cpp)
- **Result** - Exceptionless, type-safe `Result<T, E>` monad for flexible error handling and chaining. [`result_example.cpp`](examples/types/result_example.cpp)
- **Semantic Version** - Lightweight parser and representation for Semantic Versioning. [`semver_example.cpp`](examples/types/semver_example.cpp)
- **Platform Paths** - Runtime resolution of working directory, executable path, and temp directory as `std::filesystem::path`. [`paths_example.cpp`](examples/platform/paths_example.cpp)
- **Version** - Foundry's own version as `foundry::version::current`, plus the `FOUNDRY_VERSION_MAJOR`, `FOUNDRY_VERSION_MINOR`, `FOUNDRY_VERSION_PATCH` and `FOUNDRY_VERSION_STRING` macros for preprocessor checks. Include `foundry/version.h`.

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

## Related Projects

Explore other independent C++ libraries and tools built with the same focus on clean architecture and cross-platform reliability:

<table>
  <tr>
    <td width="38%" align="center" valign="middle">
      <a href="https://github.com/DMsuDev/vigil">
        <img src="https://raw.githubusercontent.com/DMsuDev/vigil/main/docs/images/vigil-terminal.svg" alt="Vigil Diagnostics & Logging Demo" width="100%"/>
      </a>
    </td>
    <td width="62%" valign="middle">
      <b>Vigil</b><br/>
      <em>Structured Logging, Assertions &amp; Crash Diagnostics for C++17</em><br/><br/>
      Built on top of <code>spdlog</code>, Vigil brings production-grade observability to C++ applications with asynchronous logging, lifecycle hooks, rate-limiting policies, scoped execution timers, and automatic stack-trace capture on fatal signals.<br/><br/>
      <a href="https://github.com/DMsuDev/vigil"><strong>View repository</strong></a>
    </td>
  </tr>
  <tr>
    <td width="38%" align="center" valign="middle">
      <a href="https://github.com/DMsuDev/Sortly">
        <img src="https://raw.githubusercontent.com/DMsuDev/Sortly/main/docs/images/preview.png" alt="Sortly Algorithm Visualizer Preview" width="100%"/>
      </a>
    </td>
    <td width="62%" valign="middle">
      <b>Sortly</b><br/>
      <em>Precomputed Step-by-Step Sorting Visualizer in C++23</em><br/><br/>
      Powered by GLFW, OpenGL, and Dear ImGui, Sortly decouples algorithm execution from rendering-recording every comparison, swap, and overwrite ahead of time to enable bidirectional playback and real-time side-by-side benchmarking.<br/><br/>
      <a href="https://github.com/DMsuDev/Sortly"><strong>View repository</strong></a>
    </td>
  </tr>
</table>

## License

**Foundry** is licensed under the **MIT License**.<br>
See [`LICENSE`](LICENSE) for more information.
