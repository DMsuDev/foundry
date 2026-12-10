# ==============================================================================
#  Description: Main project orchestrator. Manages configuration options,
#               global build settings, and subdirectories.
#
#  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
#  See LICENSE file in the project root for full license text.
# ==============================================================================

cmake_minimum_required(VERSION 3.28)

# ------------------------------------------------------------------------------
#  Modules & Helpers
# ------------------------------------------------------------------------------
set(FOUNDRY_BASE_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}")
list(APPEND CMAKE_MODULE_PATH "${FOUNDRY_BASE_FOLDER}/cmake")

# ------------------------------------------------------------------------------
#  Version
# ------------------------------------------------------------------------------
include(foundry_version)
foundry_load_version(FOUNDRY_VERSION FOUNDRY_VERSION_CORE FOUNDRY_VERSION_PRERELEASE)

# ------------------------------------------------------------------------------
#  Project
# ------------------------------------------------------------------------------
project(Foundry
  LANGUAGES   CXX
  VERSION     ${FOUNDRY_VERSION_CORE}
  DESCRIPTION "Cross-platform C++ utility library."
)
message(STATUS "${PROJECT_NAME} version: ${FOUNDRY_VERSION}")
include("${FOUNDRY_BASE_FOLDER}/cmake/helpers/build_helpers.cmake")

foundry_configure_cmake()

# ------------------------------------------------------------------------------
#  Configuration Options
# ------------------------------------------------------------------------------

# --- Build Options ---
option(FOUNDRY_BUILD_TESTS           "Build Foundry's unit-test suite."               ${PROJECT_IS_TOP_LEVEL})
option(FOUNDRY_BUILD_EXAMPLES        "Build Foundry's example programs."              ${PROJECT_IS_TOP_LEVEL})
option(FOUNDRY_BUILD_WARNINGS        "Enable strict compiler warning suites."         ${PROJECT_IS_TOP_LEVEL})
option(FOUNDRY_ENABLE_COVERAGE       "Enable code coverage for Foundry's tests."      OFF)

# --- Warnings ---
option(FOUNDRY_WARNINGS_AS_ERRORS    "Treat compiler warnings as hard errors."        OFF)

# --- Integration Tests ---
option(FOUNDRY_CONSUMER_TESTS         "Build Foundry's consumer integration tests."    OFF)
option(FOUNDRY_CONSUMER_TESTS_CLEANUP "Clean up install test artifacts after running." OFF)

# ------------------------------------------------------------------------------
#  Option Validation
# ------------------------------------------------------------------------------
if(FOUNDRY_WARNINGS_AS_ERRORS AND NOT FOUNDRY_BUILD_WARNINGS)
  message(FATAL_ERROR
    "[Foundry] FOUNDRY_WARNINGS_AS_ERRORS=ON requires FOUNDRY_BUILD_WARNINGS=ON. "
    "Either set both to ON or disable FOUNDRY_WARNINGS_AS_ERRORS.")
endif()

if(FOUNDRY_CONSUMER_TESTS_CLEANUP AND NOT FOUNDRY_CONSUMER_TESTS)
  message(FATAL_ERROR "[Foundry] FOUNDRY_CONSUMER_TESTS_CLEANUP=ON requires FOUNDRY_CONSUMER_TESTS=ON.")
endif()

if(FOUNDRY_ENABLE_COVERAGE AND NOT FOUNDRY_BUILD_TESTS)
  message(FATAL_ERROR "[Foundry] FOUNDRY_ENABLE_COVERAGE requires FOUNDRY_BUILD_TESTS=ON.")
endif()

if(EMSCRIPTEN AND BUILD_SHARED_LIBS)
  message(FATAL_ERROR
    "[Foundry] Emscripten builds use static libraries. "
    "Set BUILD_SHARED_LIBS=OFF; native platforms remain unchanged.")
endif()

# ------------------------------------------------------------------------------
#  Global Settings
# ------------------------------------------------------------------------------
if(PROJECT_IS_TOP_LEVEL)
  set_property(GLOBAL PROPERTY USE_FOLDERS ON)
endif()

# Standard install directories (bin, lib, include, etc.) with platform-specific defaults.
include(GNUInstallDirs)

if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/${CMAKE_INSTALL_BINDIR}")
  set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}")
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}")
endif()

if (DEFINED CMAKE_TOOLCHAIN_FILE)
  message(STATUS "Using toolchain file: \"${CMAKE_TOOLCHAIN_FILE}\"")
endif()

# ------------------------------------------------------------------------------
#  Emscripten Test Runtime Flags
# ------------------------------------------------------------------------------
if(EMSCRIPTEN AND FOUNDRY_BUILD_TESTS)
  # Tests use std::thread. Emscripten needs every object in the binary (Foundry,
  # GoogleTest, tests) built with -pthread. Test builds only: consumers are unaffected.
  add_compile_options(-pthread)
  add_link_options(-pthread)
endif()

# ------------------------------------------------------------------------------
#  Generated Configuration / Versioning Headers
# ------------------------------------------------------------------------------
configure_file(
  "${FOUNDRY_BASE_FOLDER}/include/foundry/version.h.in"
  "${PROJECT_BINARY_DIR}/include/foundry/version.h"
  @ONLY
)

# ------------------------------------------------------------------------------
#  Library Sources Processing
# ------------------------------------------------------------------------------
file(GLOB_RECURSE FOUNDRY_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/*.cpp")

add_library(Foundry ${FOUNDRY_SOURCES})
add_library(Foundry::Foundry ALIAS Foundry)

set_target_properties(Foundry PROPERTIES
  OUTPUT_NAME "foundry"
  DEBUG_POSTFIX "d"
)

target_include_directories(Foundry PUBLIC
  $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(Foundry PUBLIC cxx_std_17)

if(EMSCRIPTEN)
  # Foundry throws and catches exceptions, but Emscripten disables them by default.
  # PUBLIC so consumers inherit the flag.
  target_compile_options(Foundry PUBLIC -fexceptions)
  target_link_options(Foundry PUBLIC -fexceptions)
endif()

# --- Compiler & Warnings ---
foundry_configure_compiler(Foundry)
foundry_configure_warnings(Foundry)
foundry_enable_coverage(Foundry)
foundry_strip_dead_code(Foundry)

# --- Shared library macro definitions Export/Import ---
if(BUILD_SHARED_LIBS)
  target_compile_definitions(Foundry
    PUBLIC  FOUNDRY_SHARED_LIBRARY # Define for consumers of the shared library
    PRIVATE FOUNDRY_EXPORT_SYMBOLS # Define for the library itself when building
  )

  set_target_properties(Foundry
    PROPERTIES
      # Hide symbols by default unless explicitly exported (GCC/Clang)
      CXX_VISIBILITY_PRESET hidden
      VISIBILITY_INLINES_HIDDEN ON
  )
endif()

# ------------------------------------------------------------------------------
#  Install
# ------------------------------------------------------------------------------
if(PROJECT_IS_TOP_LEVEL)
  include(foundry_install)
endif()

# ------------------------------------------------------------------------------
#  Examples and Tests
# ------------------------------------------------------------------------------

if(FOUNDRY_BUILD_EXAMPLES)
  message(STATUS "Foundry: Example targets are enabled.")
  add_subdirectory(examples)
endif()

if(FOUNDRY_BUILD_TESTS OR FOUNDRY_CONSUMER_TESTS)
  message(STATUS "Foundry: Test suite execution is enabled.")
  enable_testing()
  add_subdirectory(tests)
endif()
