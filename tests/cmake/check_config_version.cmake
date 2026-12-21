# Checks which find_package() version requests the installed package accepts.
# Usage: cmake -DCONFIG_VERSION_FILE=<path> -DCURRENT_VERSION=<x.y.z> -P check_config_version.cmake

function(check_request version expected)
  set(PACKAGE_FIND_VERSION "${version}")
  string(REPLACE "." ";" _parts "${version}")
  list(GET _parts 0 PACKAGE_FIND_VERSION_MAJOR)
  list(GET _parts 1 PACKAGE_FIND_VERSION_MINOR)
  include("${CONFIG_VERSION_FILE}")
  if(PACKAGE_VERSION_COMPATIBLE AND NOT expected)
    message(FATAL_ERROR "find_package(Foundry ${version}) must be rejected by ${CURRENT_VERSION}")
  elseif(expected AND NOT PACKAGE_VERSION_COMPATIBLE)
    message(FATAL_ERROR "find_package(Foundry ${version}) must be accepted by ${CURRENT_VERSION}")
  endif()
endfunction()

string(REGEX MATCH "^[0-9]+\\.[0-9]+" _current_minor "${CURRENT_VERSION}")
check_request("0.6.0" FALSE)
check_request("${_current_minor}.0" TRUE)
