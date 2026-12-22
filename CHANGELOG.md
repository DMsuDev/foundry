# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Conventional Commits](https://www.conventionalcommits.org/) and this project adheres to [Semantic Versioning](https://semver.org/).

## [0.9.0] - 2026-12-22

### 💥 Breaking Changes

- Remove the deprecated foundry::bad_result_access alias ([ee4d689](https://github.com/DMsuDev/foundry/commit/ee4d689ca05335a0065d9069ea740e9932643ed8))

  The alias made unqualified bad_result_access ambiguous when both foundry and foundry::types were opened with using-directives. Use foundry::types::bad_result_access.
- Let the error_code path overloads throw bad_alloc ([8bd9c6b](https://github.com/DMsuDev/foundry/commit/8bd9c6bcd5585a585afa9121a705448f62cdedeb))

  They were noexcept but allocate, so running out of memory called std::terminate. They now throw std::bad_alloc, like the std::filesystem error_code overloads. Calls keep compiling; only code that depends on noexcept is affected. Closes #13.
- Remove FOUNDRY_DECLARE_FLAGS ([943ef84](https://github.com/DMsuDev/foundry/commit/943ef84ff29238b87eef1e0174842f7341c913fe))

  FOUNDRY_ENABLE_FLAGS replaces it and works for enums in any namespace. With the old macro gone, the bitwise operator templates in the global namespace go too. Replace FOUNDRY_DECLARE_FLAGS(ns::E) at global scope with FOUNDRY_ENABLE_FLAGS(E) next to the enum.

### 🔧 Maintenance

- Build consumer projects in the configuration under test ([9b623d4](https://github.com/DMsuDev/foundry/commit/9b623d43e276db6f530ad9f58d4641b166c412ad))

  With multi-config generators such as Visual Studio, --build-config received the empty CMAKE_BUILD_TYPE, so consumer tests always built Debug even under ctest -C Release.

## [0.8.0] - 2026-12-21

### 💥 Breaking Changes

- Move bad_result_access into foundry::types ([efa1e66](https://github.com/DMsuDev/foundry/commit/efa1e66d79be14907ce61b18c8c6b7a91f2ab7e2))

  It sat in foundry while Result is in foundry::types. foundry::bad_result_access remains as a deprecated alias, so existing code compiles with a deprecation warning and fails only if warnings are errors.

### 🚀 Features

- Add FOUNDRY_FLAGS_OPERATORS for namespaced enums ([203405c](https://github.com/DMsuDev/foundry/commit/203405c9b6ac738f3f6fb8ef8fdcd99b5603c512))

  - Declare the operators in the enum's namespace so local operators cannot hide them
  - Fix the FOUNDRY_DECLARE_FLAGS doc: it only works at global scope
  - Show a namespaced enum in flags_example

- Add compile-time version macros ([d105f2b](https://github.com/DMsuDev/foundry/commit/d105f2becee18ea2a124021c1a5d280d49a0200c))

- Replace FOUNDRY_FLAGS_OPERATORS with FOUNDRY_ENABLE_FLAGS ([56843ec](https://github.com/DMsuDev/foundry/commit/56843ec6f6d8c269626f997958921c2865240dfa))

  One macro next to the enum now enables Flags and declares its operators in the enum's namespace, so other operator overloads cannot hide them. FOUNDRY_DECLARE_FLAGS keeps working. The removed macro was never released.

### 🐛 Bug Fixes

- Update runners to ubuntu-24.04 for all workflows ([b95b239](https://github.com/DMsuDev/foundry/commit/b95b2391b254d7110ec794c98818e2816ee0d90f))

- Enhance third-party warning handling and coverage instrumentation ([25a79a7](https://github.com/DMsuDev/foundry/commit/25a79a7d7ac64c70081f635867ae5a246a174483))

- Update permission enum values to use FOUNDRY_BIT macro ([f0c3f10](https://github.com/DMsuDev/foundry/commit/f0c3f10186bc1558d71d43bdfaeea8ed28a33422))

- Enhance contrast and styling in foundry-workbench.svg ([6a363ec](https://github.com/DMsuDev/foundry/commit/6a363ec1409e8d3473d52efd3ca0c8f50fe29247))

- Make result.h independent of include order ([21edd0f](https://github.com/DMsuDev/foundry/commit/21edd0fcc99e99458913078725986a11e0c7f24e))

  - Move OkHolder and ErrHolder into foundry::types::detail; flags.h declared that namespace and hid foundry::detail
  - Add an umbrella header test and one standalone TU per public header

- Accept lvalue callables in ScopeGuard and RunAtExit ([4de59fe](https://github.com/DMsuDev/foundry/commit/4de59fe98676050cfe738951625585ac7ea8e2f3))

  - Replace the F&& constructors with a constrained constructor template
  - Add deduction guides so `ScopeGuard g(lambda)` still deduces F

- Allow move-only error types in Result::value ([a45b322](https://github.com/DMsuDev/foundry/commit/a45b322fe71f91236313faf89dde11f34f2ea70c))

  - Store the error in bad_result_access only when E is copy-constructible
  - Move the error into the exception from the rvalue overload of value()

- Leave the consumer's build type and PIC settings untouched ([53e37b4](https://github.com/DMsuDev/foundry/commit/53e37b49bc7aae51ef045cd76bb4512e2c663f7d))

  As a subproject, Foundry forced Release and global PIC into the parent's cache. It now sets a default build type only when it is the top-level project, and a new consumer test covers this.

- Require same minor version while Foundry is 0.x ([72264fd](https://github.com/DMsuDev/foundry/commit/72264fde2a04713d0872af3007dc1ac3fcdb98b3))

  The installed package used SameMajorVersion, so find_package(Foundry 0.6) accepted 0.7 even though 0.x minor releases may break the API. It now uses SameMinorVersion until 1.0, and a new test checks which requests are accepted.

- Allow several scope guards on one line ([a8f95c4](https://github.com/DMsuDev/foundry/commit/a8f95c457fcf84eac6b1cc5ad2262a7816ab901a))

  Guard names were built from __LINE__, so two FOUNDRY_SCOPE_EXIT on the same line did not compile. They now use __COUNTER__ where available. Macros backed by static locals keep __LINE__, so their names stay the same across translation units.

- Avoid conversion warnings for small Flags enums ([ee896f0](https://github.com/DMsuDev/foundry/commit/ee896f0fd9822960c05122d710484dda8af8d194))

  Bitwise operations on 8 and 16-bit enums were promoted to int and Clang warned when narrowing the result back. Each result is now cast to the underlying type.

- Fix coverage cache name and skip link options on static libs ([d1f553e](https://github.com/DMsuDev/foundry/commit/d1f553e55136f26f7a7193653e9c7ac7a9acfc73))

  The coverage cache variable was misspelled. foundry_strip_dead_code also set linker options on the static library, where they have no effect.

- Unbreak the Ubuntu build and clang-tidy jobs ([2902afe](https://github.com/DMsuDev/foundry/commit/2902afe79380bb4540c39d144365e653f9086ad8))

  GCC 13 rejected a useless cast of getpid() with warnings as errors, and clang-tidy 18 reported optional accesses guarded by ASSERT_TRUE, which it does not see through.

### 🚜 Refactor

- Rearrange project section and conditionally set global properties ([3128172](https://github.com/DMsuDev/foundry/commit/31281724032834789af5d4c3665b128cea65056e))

### 🛠️ Build System

- Speed up hooks and fix line-ending handling ([e1335c2](https://github.com/DMsuDev/foundry/commit/e1335c2c953151a9a926234ab3d1c1894f8a7d22))

- Make yamlfmt write LF line endings ([2aeada8](https://github.com/DMsuDev/foundry/commit/2aeada8077816994697faa42b3c83e40cb78581a))

  - yamlfmt wrote CRLF on Windows and made mixed-line-ending fail the next commit

### 🔧 Maintenance

- Allow inline HTML elements in markdownlint config ([911a962](https://github.com/DMsuDev/foundry/commit/911a96247e23cbb8994f2729dea47e5f239ba5e6))

- Ignore local AI agent files ([eb9f7fc](https://github.com/DMsuDev/foundry/commit/eb9f7fcf9bdc314856437fe3cc36b37d18b7d731))

- Drop redundant docs/plans and specs rules ([bc4f167](https://github.com/DMsuDev/foundry/commit/bc4f16778573fc528d6dec9b3320766cf8652689))

- Exercise the umbrella header ([57963b0](https://github.com/DMsuDev/foundry/commit/57963b039f7360a14350cad19772eb9265c37b09))

  - Include foundry/foundry.h instead of scope_guard.h
  - Fail if Result, Flags or the version do not behave as expected

- Add address and undefined behavior sanitizer job ([d627122](https://github.com/DMsuDev/foundry/commit/d627122356440a254b22951c6a69420f039fd09c))

  - Build and test with Clang using -fsanitize=address,undefined on Linux
  - Fail the run on the first UBSan report

- Run clang-tidy on sources, tests and examples ([35af731](https://github.com/DMsuDev/foundry/commit/35af731eb79bc84ced775f895f78641e9543673e))

  - Add .clang-tidy with a small check set and warnings as errors
  - Fix or justify the reported findings
  - Drop the .clang-format entries from .gitattributes, the file does not exist

- Test C++20 and Windows shared builds with warnings as errors ([2ec111e](https://github.com/DMsuDev/foundry/commit/2ec111e89bd55f2296747ff1dce0e5700d180832))

  - Add C++20 (Ubuntu) and shared library (Windows) jobs
  - Enable FOUNDRY_WARNINGS_AS_ERRORS in the build matrix
  - Rename Config constructor parameters to silence -Wshadow

- Run analysis on src and pin the action ([b5c828e](https://github.com/DMsuDev/foundry/commit/b5c828ed5c109241047353d204b6694520b1891e))

  - Add the missing analyze step, so results are uploaded
  - Include src/ in the triggers and analyzed paths
  - Pin codeql-action to the v4.39.7 commit

- Throw a std::exception in the RunOnce retry test ([d81b239](https://github.com/DMsuDev/foundry/commit/d81b2392cdec6135df05aac4ead38300efc81ddf))

  clang-tidy rejects throwing an int, which would fail the CI job.

- Drop a duplicate bad_result_access test ([00cf87e](https://github.com/DMsuDev/foundry/commit/00cf87e6124722720aedfbe41cb29d58da564b1e))

  ValueOnErrThrowsWithCarriedError already checks that the exception carries the error.

- Remove the publish workflow ([c5aad03](https://github.com/DMsuDev/foundry/commit/c5aad03907fe6455b2625257bf437292e89efb28))

  It packaged an archive with only include/, so anything using foundry::platform could not link, and the README documents FetchContent and add_subdirectory instead. Without the archive it would only check the tag format after the release was already published.

## [0.7.2] - 2026-12-06

### 🐛 Bug Fixes

- Handle platform mismatch gracefully in package config ([40f1e76](https://github.com/DMsuDev/foundry/commit/40f1e763b9996a6ee0b9d3e4b1c37ccedb32f18e))

  - Set `${CMAKE_FIND_PACKAGE_NAME}_FOUND` to `FALSE` instead of calling `message(FATAL_ERROR)` so optional `find_package()` calls work properly.
  - Inline error message strings to prevent CMake from joining multi-line arguments with semicolons.

- Enable `-fexceptions` on Emscripten and scope `-pthread` to tests ([c972947](https://github.com/DMsuDev/foundry/commit/c97294774fc28145ade327d8b9ea283fd82c7bbf))

  - Expose `-fexceptions` as `PUBLIC` on `Foundry` for Emscripten builds instead of only enabling it in unit tests.
  - Move `-pthread` flags to the root `CMakeLists.txt` under `FOUNDRY_BUILD_TESTS` for consistent test linkage.

## [0.7.1] - 2026-12-06

### 🚀 Features

- Add local LLVM coverage scripts for PowerShell and Batch ([673d179](https://github.com/DMsuDev/foundry/commit/673d179d88d744c3746b9603c696797eacb33a2e))

  - Auto-detect repo root via CMakeLists.txt
  - Support Ninja + clang++ and Visual Studio ClangCL toolsets
  - Add --configure and --no-open flags with clean error formatting
  - Exclude external dependencies and test files from llvm-cov reports

### 🛠️ Build System

- Add Emscripten package compatibility guard and unify library naming ([232c81e](https://github.com/DMsuDev/foundry/commit/232c81e3bec94c153997d85fb428cddba2f71fe8))

  - Reject native/Emscripten mismatches in FoundryConfig.cmake.in
  - Apply consistent output name and debug postfix to both static and shared builds
  - Skip coverage instrumentation with a warning under Emscripten
  - Reorder option validation and remove redundant BUILD_SHARED_LIBS option

### 🔧 Maintenance

- Clean up platform headers in paths implementation ([dd78364](https://github.com/DMsuDev/foundry/commit/dd783640f9afadb44a2cb97d077bf5dc234df021))

- Expand path unit tests for error paths and edge cases ([1a632a6](https://github.com/DMsuDev/foundry/commit/1a632a690d8e17f115587ef4693da4c627a2c991))

  - Verify error_code overloads clear previous errors
  - Add RAII guards for cwd, env vars, and Emscripten /tmp
  - Test failure and exception paths for working_directory and temp_directory
  - Use unique PID + counter suffixes to avoid parallel test collisions

- Filter test/build files and handle lcov errors ([e27a8db](https://github.com/DMsuDev/foundry/commit/e27a8dbe14b4b268feb1f8b0f51d5938ce4eff46))

  - Exclude tests/ and build/ artifacts from lcov capture
  - Print coverage summary table in CI logs

- Set base-directory in lcov capture to keep project headers ([4c047a8](https://github.com/DMsuDev/foundry/commit/4c047a894ca70f0c058878cf66b3aaa56b63ef2a))

## [0.7.0] - 2026-12-05

### 🚀 Features

- Add Emscripten support ([38fc997](https://github.com/DMsuDev/foundry/commit/38fc997570bad3dcad81dce9af72a05e4f475fdf))

  - Enable GCC/Clang visibility attributes and guard against shared builds on Emscripten
  - Support MEMFS temp_directory and return not_supported for executable_path on WebAssembly
  - Add Emscripten build/test job to CI and document usage in README

### 🐛 Bug Fixes

- Enable pthreads and exceptions for Emscripten test target ([dad7686](https://github.com/DMsuDev/foundry/commit/dad7686832dedc4c6de3fe4d60d66189af104f20))

  - Add -pthread and -fexceptions flags to foundry_tests when building with Emscripten

- Propagate Emscripten flags to dependencies and silence nodiscard warnings ([217ca7b](https://github.com/DMsuDev/foundry/commit/217ca7ba3c141d00fd5b396d602e3fd3ed8a33cd))

  - Apply -pthread and -fexceptions globally in tests so GoogleTest links cleanly with shared memory
  - Cast nodiscard return values to void inside EXPECT_THROW assertions in test_path.cpp

## [0.6.0] - 2026-10-09

### 💥 Breaking Changes

- Enhance Result error access and swapping ([7a0574e](https://github.com/DMsuDev/foundry/commit/7a0574ea87469e6c909f2a98a0d1fd712bd394e2))

  - Make bad_result_access a template that carries the error value when value() is accessed on an error result.
  - Add error() to bad_result_access to retrieve the optional carried error.
  - Add value_type and error_type aliases to Result.
  - Implement member and ADL-compatible swap for Result.

> ⚠️ bad_result_access is now a class template and must be referenced as bad_result_access<E>. Update existing exception handlers and usages accordingly.

### 🚀 Features

- Expose library version through main header ([9347198](https://github.com/DMsuDev/foundry/commit/93471982f08e9ea8dcfe6948294081d4ec85f2c2))

### 🐛 Bug Fixes

- Rely on --no-external for lcov filtering ([4bd02af](https://github.com/DMsuDev/foundry/commit/4bd02af663d58ebf2e02f4f767bf240fec166848))

- Improve logic in at_least method for version comparison ([9c53594](https://github.com/DMsuDev/foundry/commit/9c53594fe583e50648b7f0e47d1b31e5485f9b02))

- Correct Apple conditionals and include <cerrno> ([20cd96d](https://github.com/DMsuDev/foundry/commit/20cd96d39fe04fa40070f4859aa1e960ff36f3f7))

- Improve RPATH configuration and default build type ([9c5b138](https://github.com/DMsuDev/foundry/commit/9c5b13804a6dc67363c9f93f0acfa04e1fb89dd7))

- Enhance configuration checks and improve error handling ([8b42a13](https://github.com/DMsuDev/foundry/commit/8b42a133fd4efa97f50afeb90daba5f47903fc25))

- Correct has method logic and add bitwise XOR operator for Flags ([d5dd205](https://github.com/DMsuDev/foundry/commit/d5dd205993c10978552f4812130a670b788ff7ca))

### 🔧 Maintenance

- Update paths include and `workflow_dispatch` ([b02fda7](https://github.com/DMsuDev/foundry/commit/b02fda766fb1645cbd2f552e8853ae570df7728e))

- Verify error propagation in Result access exceptions ([b9130ad](https://github.com/DMsuDev/foundry/commit/b9130ad64e948145a4079181b67aa0ed921e8c1d))

## [0.5.0] - 2026-09-21

### 💥 Breaking Changes

- Align Result<T,E> monadic API with std::expected (C++23) ([45ab46b](https://github.com/DMsuDev/foundry/commit/45ab46b213ff768b70d2c626d7499a67f64a24bf))

  Renamed methods to mirror the C++23 std::expected interface. Added error_or(), const&& overloads for value() and error(), rvalue overloads for inspect() and inspect_error(), and std::decay_t on transform() and transform_error() return types. Factory constructors no longer require T or E to be default-constructible.

> ⚠️ map(), map_error() and is_error() are removed.
- Replace .map(f)           with .transform(f)
- Replace .map_error(f) with .transform_error(f)
- Replace .is_error()       with .has_error()

### 🚀 Features

- Add `std::error_code` overloads to `path utilities` ([548b48e](https://github.com/DMsuDev/foundry/commit/548b48e5304485ff8619ec519ea7f666a6aa303b))

  - Add non-throwing `std::error_code&` overloads for `working_directory`, `executable_path`, `executable_directory`, and `temp_directory`
  - Replace runtime exceptions with standard `std::system_error` in throwing overloads

### 🐛 Bug Fixes

- Rename target export macro to `FOUNDRY_EXPORT_SYMBOLS` ([5f3a667](https://github.com/DMsuDev/foundry/commit/5f3a667d39fd762aed133cd1859ebc65b8f9ddb8))

- Resolve executable path to canonical form on macOS ([2932d69](https://github.com/DMsuDev/foundry/commit/2932d691e8d5f46a6be322df1b91470b1f4d9876))

  - Use `std::filesystem::canonical` on macOS to resolve symlinks and relative components
  - Propagate filesystem error codes on canonicalization failure

- Force -O0 flag when coverage is enabled ([2259ecf](https://github.com/DMsuDev/foundry/commit/2259ecfdea332fa506ad4e979decd9cf75ce5855))

- Correct lcov exclude pattern for tests directory ([ee6d134](https://github.com/DMsuDev/foundry/commit/ee6d134f47707d911b83844d32f57a2b5c970a9b))

### 🛠️ Build System

- Add `FOUNDRY_ENABLE_COVERAGE` option and helper function ([75fc57a](https://github.com/DMsuDev/foundry/commit/75fc57a4a451cb4dba732f49acc0c2cf095febb0))

  - Introduce `FOUNDRY_ENABLE_COVERAGE` option with `FOUNDRY_BUILD_TESTS` dependency validation
  - Add `foundry_enable_coverage` CMake helper to apply coverage flags for GCC and Clang targets
  - Apply coverage instrumentation to main library and unit test targets

### 🔧 Maintenance

- Align `Result<T, E>` tests and examples with updated API ([e6e5c6d](https://github.com/DMsuDev/foundry/commit/e6e5c6d5e8cb2e11bfa9f0724418244614ba05e0))

  - Update method calls to `has_error()`, `transform()`, and `transform_error()`
  - Add tests and example for non-default-constructible types
  - Expand test coverage for `error_or()`, identical `T`/`E` types, and enum errors

- Refactor path tests to cover `std::error_code` overloads ([c399bcc](https://github.com/DMsuDev/foundry/commit/c399bcce23b0cce202a2e0f82a670645520ab635))

- Use `__LINE__` for unique name macro ([9f54a71](https://github.com/DMsuDev/foundry/commit/9f54a715e28923cc2c11327567e8259f8269d99f))

- Fix explicit lambda return types in `Result` transform tests ([be54205](https://github.com/DMsuDev/foundry/commit/be542051cd4789f1b0e204dc02c5ff2cebc4be3e))

- Add code coverage workflow ([2e17cbc](https://github.com/DMsuDev/foundry/commit/2e17cbcb1bf1d650d41c5e0942cd4bb3f1eb3f75))

## [0.4.0] - 2026-09-20

### 🚀 Features

- Add SemanticVersion container, parser, and tests ([a1dd22f](https://github.com/DMsuDev/foundry/commit/a1dd22f0097bbdce8c927f167eb2cb0b57c72a07))

  - Add foundry::types::SemanticVersion supporting the full SemVer 2.0.0 specification
  - Support core versioning, pre-release identifiers, and build metadata parsing/serialization
  - Implement precedence rules ignoring build metadata during comparison
  - Add semver_example demonstration code and comprehensive unit tests

- Add Result<T, E> class for type-safe error handling ([7713d79](https://github.com/DMsuDev/foundry/commit/7713d794268de21e9edf8387d784d1abb3182c72))

  - Add template class Result<T, E> representing success or error states
  - Support value access, fallback strategies, and bad_result_access exception
  - Implement monadic methods: map, map_error, and_then, or_else, inspect
  - Add unit tests using Google Test and usage examples in result_example.cpp

### 🚜 Refactor

- Simplify versioning system using SemanticVersion ([dc18a3a](https://github.com/DMsuDev/foundry/commit/dc18a3a7eff3edc5f5fe19eb1da2f23f5509b3e5))

  - Update CMake foundry_load_version function to parse core version and prerelease tag separately
  - Replace legacy macro-based version.h.in with a single foundry::types::SemanticVersion instance
  - Update target properties in CMakeLists.txt with clean binary naming and symbol visibility settings

### 🔧 Maintenance

- Update foundry.h umbrella header and clean up old files ([0e1ba2b](https://github.com/DMsuDev/foundry/commit/0e1ba2b73155e7ecb3294399c315d9d61140d30d))

## [0.3.0] - 2026-09-17

### 🚀 Features

- Add visibility macros header for shared library exports ([e2804bb](https://github.com/DMsuDev/foundry/commit/e2804bb0cdf1cbb41974ae4e4359fd127f5f9bd1))

- Add platform paths utilities, example, and unit tests ([2bbe110](https://github.com/DMsuDev/foundry/commit/2bbe110a7d81b5d3ca97410e84b70a953fcd5e92))

  - Add cross-platform runtime path utilities in foundry::platform namespace:
    working_directory(), executable_path(), executable_directory(), and temp_directory()
  - Implement Windows, Linux, and macOS OS-specific path resolution

### 🐛 Bug Fixes

- Remove redundant release existence check ([9027d24](https://github.com/DMsuDev/foundry/commit/9027d244ddd11ec5763a2e7cfd2a1c95cc87861b))

- Enforce C++17 feature in PUBLIC scope for Foundry target ([e498528](https://github.com/DMsuDev/foundry/commit/e498528d460c499c4ea6c3c934c8520696b93784))

### 🛠️ Build System

- Convert Foundry from interface to static/shared target ([e9feacf](https://github.com/DMsuDev/foundry/commit/e9feacf0ca58fc6efaa2e7558d05511546491929))

  - Change Foundry target from INTERFACE to standard library using globbed sources
  - Add BUILD_SHARED_LIBS option (default OFF)
  - Update target_include_directories scope from INTERFACE to PUBLIC
  - Add export/import macro definitions and default symbol visibility for shared builds

## [0.2.1] - 2026-09-13

### 🛠️ Build System

- Restructure test architecture and add consumer integration tests ([5895c0c](https://github.com/DMsuDev/foundry/commit/5895c0cc8fcff2682ae555d54b5e6cc20ba3ea0e))

  - Restructure `tests/` into `unit/` and CMake integration subdirectories
  - Move GoogleTest setup logic into `tests/unit/CMakeLists.txt`
  - Add consumer integration tests for `add_subdirectory` and `FetchContent`
  - Introduce `FOUNDRY_INSTALL_TESTS_CLEANUP` option and validation logic

- Remove redundant INCLUDES DESTINATION from target install ([5022249](https://github.com/DMsuDev/foundry/commit/5022249ad1c663cd3737f95fb7104d8278323f42))

### 🔧 Maintenance

- Generate version header and check release existence in workflow ([ebba698](https://github.com/DMsuDev/foundry/commit/ebba6986fad4957e4a556c407d1336ba5e4a2577))

- Add macOS matrix runner and enable consumer integration tests ([c40c031](https://github.com/DMsuDev/foundry/commit/c40c031bb9c3d2af7a2e34b2631e452b82f9457d))

  - Include `cmake/**` in workflow path triggers for `push` and `pull_request`
  - Add `macos-latest` to matrix OS runners
  - Enable `FOUNDRY_CONSUMER_TESTS` and `FOUNDRY_CONSUMER_TESTS_CLEANUP` in build steps

## [0.2.0] - 2026-09-12

### 💥 Breaking Changes

- Redesign scope guard macros to use block syntax ([a6b9862](https://github.com/DMsuDev/foundry/commit/a6b9862edb9d5910992f5157df24749724dd0801))

> ⚠️ `FOUNDRY_SCOPE_EXIT` and `FOUNDRY_SCOPE_EXIT_NAMED` now expect a block `{ ... };` instead of taking code as a macro argument.

- Updated `FOUNDRY_SCOPE_EXIT` and `FOUNDRY_SCOPE_EXIT_NAMED` to follow block syntax
- Added `[[maybe_unused]]` to prevent compiler warnings
- Tightened `ScopeGuard` type constraint with `std::is_invocable_r_v`

To migrate your code:
- Replace `FOUNDRY_SCOPE_EXIT(code);` with `FOUNDRY_SCOPE_EXIT { code; };`
- Replace `FOUNDRY_SCOPE_EXIT_NAMED(name, code);` with `FOUNDRY_SCOPE_EXIT_NAMED(name) { code; };`

### 🚀 Features

- Add FOUNDRY_RUN_ONCE and FOUNDRY_RUN_AT_EXIT utilities ([2af0855](https://github.com/DMsuDev/foundry/commit/2af0855d787d17425ab4801f0ca5d266e6692fd1))

  - Core utilities: Introduced thread-safe `RunOnce` and `RunAtExit` wrappers with block-syntax macros (`FOUNDRY_RUN_ONCE`, `FOUNDRY_RUN_AT_EXIT`).
  - Test coverage: Added unit tests covering thread safety, conditional execution, and LIFO destruction ordering.
  - Documentation & Examples: Included `run_once_example` showcasing initialization and shutdown usage patterns.

### 🐛 Bug Fixes

- Prevent installing header template files ([98e334c](https://github.com/DMsuDev/foundry/commit/98e334cf7fc7a1584c2c1ecca8931faa7a533cf4))

- Wrap enable_flags specialization in detail namespace ([6747cce](https://github.com/DMsuDev/foundry/commit/6747cce8b3ab99b977eb566c8c61ba2b9459f789))

  - Wrap `enable_flags<E>` template specialization in `foundry::types::detail` namespace within `FOUNDRY_DECLARE_FLAGS`
  - Fixes compilation error when macro is invoked from inside a custom namespace

### 🔧 Maintenance

- Add CI build workflow and CodeQL static analysis ([1f8eb0d](https://github.com/DMsuDev/foundry/commit/1f8eb0d498048821e301110e72eb10fa6db4e8e3))

- Fix Windows line continuation syntax in CI workflow ([ea9ae40](https://github.com/DMsuDev/foundry/commit/ea9ae409a207617a10721236919dc2073c3d0e1c))

## [0.1.1] - 2026-09-11

### 💥 Breaking Changes

- Rename scope exit macros to FOUNDRY_SCOPE_EXIT ([215c418](https://github.com/DMsuDev/foundry/commit/215c418b1c7c2725666f5a5b3fb91881ba97ca45))

> ⚠️ The scope exit macros have been renamed to simplify the API and prevent name collision issues with multiple macro expansions on the same line.

- Renamed `FOUNDRY_ON_SCOPE_EXIT` to `FOUNDRY_SCOPE_EXIT`
- Renamed `FOUNDRY_ON_SCOPE_EXIT_NAMED` to `FOUNDRY_SCOPE_EXIT_NAMED`
- Updated macro expansion to use `__COUNTER__` instead of `__LINE__` for unique identifier generation
- Cleaned up usage syntax (passing statements directly without surrounding `{}`)

To migrate your code:
- Replace all occurrences of `FOUNDRY_ON_SCOPE_EXIT({ code });` with `FOUNDRY_SCOPE_EXIT(code;)`
- Replace all occurrences of `FOUNDRY_ON_SCOPE_EXIT_NAMED(name, { code });` with `FOUNDRY_SCOPE_EXIT_NAMED(name, { code; })`

## [0.1.0] - 2026-09-10

### 🏗️ Project Setup

- Initialize project scaffolding ([c688c1b](https://github.com/DMsuDev/foundry/commit/c688c1b03161c1ac597f7e3f127581b289f884ff))

  - Add project configuration files (.editorconfig, .gitattributes, .gitignore)
  - Configure CMake build environment, code style, and developer tooling (.markdownlint.yaml, .pre-commit-config.yaml)
  - Add GitHub Action workflows for pre-releases, release publishing, and Dependabot
  - Add GitHub community health templates (issue templates, PR template, CODEOWNERS, FUNDING)

### 🚀 Features

- Add `ScopeGuard` utility ([9b5f1ed](https://github.com/DMsuDev/foundry/commit/9b5f1ede27569b05f872f814d0d20809483092e1))

  Add a RAII scope guard to `foundry::memory` for executing cleanup actions when leaving scope. Supports move semantics, dismissal, and exception-safe destruction, with accompanying scope macros, unit tests, and an example.

- Add `Flags<E>` and `FOUNDRY_BIT` macros ([db95e40](https://github.com/DMsuDev/foundry/commit/db95e405cb69b810a061a1bc64d06b59ac1e6bfa))

  Introduce a type-safe bitmask wrapper over scoped enums in `foundry::types` with opt-in macro support and bitwise operators.

  - Add `Flags<E>` class template and `FOUNDRY_DECLARE_FLAGS` macro.
  - Add `FOUNDRY_BIT` and `FOUNDRY_BIT64` helper macros in `foundry/types/bitmask.h`.
  - Include bitwise operators (`|`, `&`, `^`, `~`) and mutations (`set`, `unset`, `toggle`, `clear`).

<!-- generated by git-cliff -->
