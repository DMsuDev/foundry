# ==============================================================================
#  TEST SUITE ORCHESTRATOR
# ==============================================================================
#  Orchestrates test execution across two tiers:
#    - Unit (unit/)         : Fast GoogleTest suite (FOUNDRY_BUILD_TESTS)
#    - Integration (cmake_*): CMake consumer tests  (FOUNDRY_CONSUMER_TESTS)
#
#  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
#  See LICENSE file in the project root for full license text.
# ==============================================================================

if(FOUNDRY_BUILD_TESTS)
  add_subdirectory(unit)
endif()

# ------------------------------------------------------------------------------
#  Install / Consumer Integration Tests (opt-in, slow)
# ------------------------------------------------------------------------------

if(FOUNDRY_CONSUMER_TESTS)
  message(STATUS "Foundry: Registering install/consumer integration tests.")

  add_subdirectory(cmake_fetch_content)
  add_subdirectory(cmake_add_subdirectory)

  # The package version file is only generated for top-level builds.
  if(PROJECT_IS_TOP_LEVEL)
    add_test(NAME cmake_config_version
      COMMAND "${CMAKE_COMMAND}"
        "-DCONFIG_VERSION_FILE=${PROJECT_BINARY_DIR}/cmake/FoundryConfigVersion.cmake"
        "-DCURRENT_VERSION=${PROJECT_VERSION}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/check_config_version.cmake"
    )
  endif()
endif()
