# Foundry

[![C++17](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=flat&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Coverage](https://codecov.io/gh/DMsuDev/foundry/graph/badge.svg)](https://codecov.io/gh/DMsuDev/foundry)
[![Version](https://img.shields.io/github/v/release/DMsuDev/foundry?style=flat&label=Version&color=purple)](https://github.com/DMsuDev/foundry/releases/latest)
[![License MIT](https://img.shields.io/github/license/DMsuDev/foundry?style=flat&label=License&logo=open-source-initiative&logoColor=white)](https://github.com/DMsuDev/foundry/blob/main/LICENSE)
![Platforms](https://img.shields.io/badge/Platforms-Linux%20%7C%20macOS%20%7C%20Windows%20%7C%20WebAssembly-654FF0?style=flat&logo=webassembly&logoColor=white)

**Foundry** is a cross-platform C++ utility library that collects small, self-contained tools commonly needed across projects, so they don't have to be rewritten each time. It focuses on a handful of dependency-light building blocks with clear, minimal APIs.

Built with **C++17** as its baseline standard, Foundry targets **Linux, macOS, Windows, and WebAssembly (Emscripten)**, and each utility can be adopted on its own without pulling in the rest of the library.

## Features

- **Scope Guard** - Cleanup code guaranteed to run on scope exit, early return, or exception. [`scope_guard_example.cpp`](examples/memory/scope_guard_example.cpp)
- **Run Once / Run At Exit** - One-shot execution per call site and lambda-based `atexit` registration with LIFO ordering. [`run_once_example.cpp`](examples/memory/run_once_example.cpp)
- **Flags** - Type-safe bitmask container for `enum class` values with compile-time mixing prevention. [`flags_example.cpp`](examples/types/flags_example.cpp)
- **Result** - Exceptionless, type-safe `Result<T, E>` monad for flexible error handling and chaining. [`result_example.cpp`](examples/types/result_example.cpp)
- **Semantic Version** - Lightweight parser and representation for Semantic Versioning. [`semver_example.cpp`](examples/types/semver_example.cpp)
- **Platform Paths** - Runtime resolution of working directory, executable path, and temp directory as `std::filesystem::path`. [`paths_example.cpp`](examples/platform/paths_example.cpp)

## CMake integration

Foundry can be integrated into a CMake project using either `FetchContent` or `add_subdirectory()`.

### FetchContent

```cmake
include(FetchContent)

FetchContent_Declare(
  foundry
  GIT_REPOSITORY https://github.com/DMsuDev/foundry.git
  GIT_TAG        # pin to a release tag or commit hash
  GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(foundry)
target_link_libraries(my_app PRIVATE Foundry::Foundry)
```

### Subdirectory

```cmake
add_subdirectory(vendor/foundry)
target_link_libraries(my_app PRIVATE Foundry::Foundry)
```

### Emscripten

Build Foundry as a static library using Emscripten's CMake wrapper:

```sh
emcmake cmake -S . -B build-emscripten -DBUILD_SHARED_LIBS=OFF
cmake --build build-emscripten
```

> **Note:** On WebAssembly, `working_directory()` and `temp_directory()` (`/tmp`) operate on Emscripten's virtual filesystem (MEMFS), while `executable_path()` and `executable_directory()` return `std::errc::not_supported`.

## License

**Foundry** is licensed under the **MIT License**.<br>
See [`LICENSE`](LICENSE) for more information.
