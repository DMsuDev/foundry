# ==============================================================================
#  FOUNDRY - INSTALL INTEGRATION TEST: cmake_add_subdirectory (consumer project)
# ==============================================================================
#  Description: Standalone consumer project simulating an external user who
#               vendors Foundry directly via add_subdirectory().
#
#  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
#  See LICENSE file in the project root for full license text.
# ==============================================================================

cmake_minimum_required(VERSION 3.28)

project(foundry_smoke_add_subdirectory LANGUAGES CXX)

if(NOT DEFINED FOUNDRY_SOURCE_DIR)
  message(FATAL_ERROR "FOUNDRY_SOURCE_DIR must be provided (path to the Foundry source root).")
endif()

# Foundry must not change the build type the consumer chose (or left empty).
set(_consumer_build_type "${CMAKE_BUILD_TYPE}")
add_subdirectory("${FOUNDRY_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/foundry_vendored")
if(NOT "${CMAKE_BUILD_TYPE}" STREQUAL "${_consumer_build_type}")
  message(FATAL_ERROR "Foundry changed the consumer's CMAKE_BUILD_TYPE")
endif()

add_executable(foundry_smoke main.cpp)

target_link_libraries(foundry_smoke PRIVATE Foundry::Foundry)

target_compile_features(foundry_smoke PRIVATE cxx_std_17)

# Pin the output path regardless of single- vs multi-config generator so the
# harness in ../CMakeLists.txt can locate the binary with a fixed --test-command.
set(foundry_smoke_output_dir "${CMAKE_CURRENT_BINARY_DIR}/bin")
set_target_properties(foundry_smoke PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY                 "${foundry_smoke_output_dir}"
  RUNTIME_OUTPUT_DIRECTORY_DEBUG           "${foundry_smoke_output_dir}"
  RUNTIME_OUTPUT_DIRECTORY_RELEASE         "${foundry_smoke_output_dir}"
  RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL      "${foundry_smoke_output_dir}"
  RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO  "${foundry_smoke_output_dir}"
)
