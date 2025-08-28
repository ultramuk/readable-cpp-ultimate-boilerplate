# =============================================================================
# External Dependencies Management
# =============================================================================

include(FetchContent)

# =============================================================================
# Fetch External Dependencies Function
# =============================================================================
function(add_external_dependency NAME REPO TAG DESCRIPTION)
  set(options "")
  set(oneValueArgs "")
  set(multiValueArgs BUILD_OPTIONS)
  cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

  message(STATUS "  ${NAME}: ${DESCRIPTION}")

  foreach(option ${ARG_BUILD_OPTIONS})
    set(${option} CACHE INTERNAL "")
  endforeach()

  FetchContent_Declare(
    ${NAME}
    GIT_REPOSITORY ${REPO}
    GIT_TAG ${TAG}
    GIT_SHALLOW TRUE
  )

  FetchContent_MakeAvailable(${NAME})
endfunction()

# =============================================================================
# Configuration Summary
# =============================================================================
message(STATUS "")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "External Dependencies Configuration")
message(STATUS "")
message(STATUS "Dependencies")

# Add each dependency subdirectory
add_subdirectory(fmt)
add_subdirectory(json)
add_subdirectory(catch2)

message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "")
