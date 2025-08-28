cmake_minimum_required(VERSION 3.16)

# =============================================================================
# USER CONFIGURABLE SECTION
# =============================================================================
project(cpp_ultimate_boilerplate
  VERSION 1.0.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17 CACHE STRING "C++ Standard")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()

option(BUILD_TESTS "Build test suite" ON)
option(ENABLE_COVERAGE "Enable code coverage" ON)
option(ENFORCE_VALIDATION "Enforce code validation before build" ON)

set(COVERAGE_TARGET_PERCENT "80" CACHE STRING "Target code coverage percentage")
set(COVERAGE_TOOL "gcovr" CACHE STRING "Code coverage tool to use")

set(GCC_WARNING_FLAGS "-Wall -Wextra -Werror" CACHE STRING "GCC warning flags")
set(CLANG_WARNING_FLAGS "-Wall -Wextra -Werror" CACHE STRING "Clang warning flags")
set(MSVC_WARNING_FLAGS "/W4 /WX /permissive-" CACHE STRING "MSVC warning flags")

set(GCC_DEBUG_FLAGS "-g -O0" CACHE STRING "GCC debug flags")
set(CLANG_DEBUG_FLAGS "-g -O0" CACHE STRING "Clang debug flags")
set(MSVC_DEBUG_FLAGS "/Od /DEBUG" CACHE STRING "MSVC debug flags")
set(DEBUG_DEFINITIONS "DEBUG_MODE" CACHE STRING "Debug mode preprocessor definitions")

set(GCC_RELEASE_FLAGS "-O3 -DNDEBUG" CACHE STRING "GCC release flags")
set(CLANG_RELEASE_FLAGS "-O3 -DNDEBUG" CACHE STRING "Clang release flags")
set(MSVC_RELEASE_FLAGS "/O2 /DNDEBUG" CACHE STRING "MSVC release flags")
set(RELEASE_DEFINITIONS "RELEASE_MODE" CACHE STRING "Release mode preprocessor definitions")

# =============================================================================
# END OF USER CONFIGURABLE SECTION
# =============================================================================

# =============================================================================
# AUTOMATED SECTION
# =============================================================================

# =============================================================================
# Platform Detection (Automatic)
# =============================================================================
if(WIN32)
  set(PLATFORM_NAME "Windows")
elseif(APPLE)
  set(PLATFORM_NAME "macOS")
elseif(UNIX)
  set(PLATFORM_NAME "Linux")
else()
  message(FATAL_ERROR "Unsupported platform: ${CMAKE_SYSTEM_NAME}")
endif()

# =============================================================================
# Compiler Detection and Configuration (Automatic)
# =============================================================================
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  separate_arguments(GCC_WARNING_FLAGS_LIST UNIX_COMMAND ${GCC_WARNING_FLAGS})
  add_compile_options(${GCC_WARNING_FLAGS_LIST})

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
  separate_arguments(CLANG_WARNING_FLAGS_LIST UNIX_COMMAND ${CLANG_WARNING_FLAGS})
  add_compile_options(${CLANG_WARNING_FLAGS_LIST})

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  separate_arguments(MSVC_WARNING_FLAGS_LIST WINDOWS_COMMAND ${MSVC_WARNING_FLAGS})
  add_compile_options(${MSVC_WARNING_FLAGS_LIST})

else()
  message(WARNING "Unknown compiler: ${CMAKE_CXX_COMPILER_ID}")
endif()

# =============================================================================
# Build Type Specific Settings (Automatic)
# =============================================================================
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  separate_arguments(DEBUG_DEFINITIONS_LIST UNIX_COMMAND ${DEBUG_DEFINITIONS})
  add_compile_definitions(${DEBUG_DEFINITIONS_LIST})

  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    separate_arguments(GCC_DEBUG_FLAGS_LIST UNIX_COMMAND ${GCC_DEBUG_FLAGS})
    add_compile_options(${GCC_DEBUG_FLAGS_LIST})
  elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    separate_arguments(CLANG_DEBUG_FLAGS_LIST UNIX_COMMAND ${CLANG_DEBUG_FLAGS})
    add_compile_options(${CLANG_DEBUG_FLAGS_LIST})
  elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    separate_arguments(MSVC_DEBUG_FLAGS_LIST WINDOWS_COMMAND ${MSVC_DEBUG_FLAGS})
    add_compile_options(${MSVC_DEBUG_FLAGS_LIST})
  endif()

elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
  separate_arguments(RELEASE_DEFINITIONS_LIST UNIX_COMMAND ${RELEASE_DEFINITIONS})
  add_compile_definitions(${RELEASE_DEFINITIONS_LIST})

  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    separate_arguments(GCC_RELEASE_FLAGS_LIST UNIX_COMMAND ${GCC_RELEASE_FLAGS})
    add_compile_options(${GCC_RELEASE_FLAGS_LIST})
  elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    separate_arguments(CLANG_RELEASE_FLAGS_LIST UNIX_COMMAND ${CLANG_RELEASE_FLAGS})
    add_compile_options(${CLANG_RELEASE_FLAGS_LIST})
  elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    separate_arguments(MSVC_RELEASE_FLAGS_LIST WINDOWS_COMMAND ${MSVC_RELEASE_FLAGS})
    add_compile_options(${MSVC_RELEASE_FLAGS_LIST})
  endif()
endif()

# =============================================================================
# Project Variables Setup (Automatic)
# =============================================================================
string(TOUPPER ${PROJECT_NAME} PROJECT_NAME_PREFIX)
string(REPLACE "-" "_" PROJECT_NAME_PREFIX ${PROJECT_NAME_PREFIX})

set(${PROJECT_NAME_PREFIX}_ROOT_PATH ${CMAKE_SOURCE_DIR})
set(${PROJECT_NAME_PREFIX}_BUILD_PATH ${CMAKE_BINARY_DIR})
set(${PROJECT_NAME_PREFIX}_DEPENDENCY_PATH ${CMAKE_SOURCE_DIR}/dependency)
set(${PROJECT_NAME_PREFIX}_LIBRARY_PATH ${CMAKE_SOURCE_DIR}/library)
set(${PROJECT_NAME_PREFIX}_SOURCE_PATH ${CMAKE_SOURCE_DIR}/library/source)
set(${PROJECT_NAME_PREFIX}_INCLUDE_PATH ${CMAKE_SOURCE_DIR}/library/include)
set(${PROJECT_NAME_PREFIX}_DEPENDENCY_PATH ${CMAKE_SOURCE_DIR}/dependency)
set(${PROJECT_NAME_PREFIX}_EXECUTABLES_PATH ${CMAKE_SOURCE_DIR}/application)
set(${PROJECT_NAME_PREFIX}_VALIDATION_PATH ${CMAKE_SOURCE_DIR}/validation)
set(${PROJECT_NAME_PREFIX}_TEST_PATH ${CMAKE_SOURCE_DIR}/test)
set(${PROJECT_NAME_PREFIX}_CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  set(COMPILER_FEATURES "GNU GCC")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
  set(COMPILER_FEATURES "LLVM Clang")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  set(COMPILER_FEATURES "Microsoft Visual C++")
else()
  set(COMPILER_FEATURES "Unknown")
endif()

get_directory_property(COMPILER_FLAGS COMPILE_OPTIONS)
string(REPLACE ";" " " COMPILER_FLAGS "${COMPILER_FLAGS}")

# =============================================================================
# Project Summary Function Definition (Automatic)
# =============================================================================
function(print_project_summary project_name_prefix)
  if(NOT project_name_prefix)
    message(FATAL_ERROR "print_project_summary: project_name_prefix argument is required.")
    return()
  endif()

  message(STATUS "")
  message(STATUS "-----------------------------------------------------------------------------")
  message(STATUS "Configuration summary for ${PROJECT_NAME}")
  message(STATUS "")
  message(STATUS "System Configurations")
  message(STATUS "  Architecture: ${CMAKE_SYSTEM_PROCESSOR}")
  message(STATUS "  Name:         ${CMAKE_SYSTEM_NAME}")
  message(STATUS "  Version:      ${CMAKE_SYSTEM_VERSION}")
  message(STATUS "  Platform:     ${PLATFORM_NAME}")
  message(STATUS "")
  message(STATUS "Project Configurations")
  message(STATUS "  Name:         ${PROJECT_NAME}")
  message(STATUS "  Version:      ${PROJECT_VERSION}")

  if(PROJECT_DESCRIPTION)
    message(STATUS "  Description:  ${PROJECT_DESCRIPTION}")
  endif()

  if(PROJECT_HOMEPAGE_URL)
    message(STATUS "  Homepage URL: ${PROJECT_HOMEPAGE_URL}")
  endif()

  message(STATUS "")
  message(STATUS "C++ Compiler Configurations")
  message(STATUS "  Compiler ID:        ${CMAKE_CXX_COMPILER_ID}")
  message(STATUS "  Compiler Version:   ${CMAKE_CXX_COMPILER_VERSION}")
  message(STATUS "  Compiler Path:      ${CMAKE_CXX_COMPILER}")
  message(STATUS "  C++ Standard:       ${CMAKE_CXX_STANDARD}")
  message(STATUS "  Build Type:         ${CMAKE_BUILD_TYPE}")
  message(STATUS "  Compiler Features:  ${COMPILER_FEATURES}")

  if(COMPILER_FLAGS)
    message(STATUS "  Compiler Flags:     ${COMPILER_FLAGS}")
  endif()

  message(STATUS "")
  message(STATUS "Project Paths (Prefix: ${project_name_prefix})")
  message(STATUS "  Root:          ${${project_name_prefix}_ROOT_PATH}")
  message(STATUS "  Build:         ${${project_name_prefix}_BUILD_PATH}")
  message(STATUS "  Library:       ${${project_name_prefix}_LIBRARY_PATH}")
  message(STATUS "  Source:        ${${project_name_prefix}_SOURCE_PATH}")
  message(STATUS "  Include:       ${${project_name_prefix}_INCLUDE_PATH}")
  message(STATUS "  Dependency:    ${${project_name_prefix}_DEPENDENCY_PATH}")
  message(STATUS "  Executables:   ${${project_name_prefix}_EXECUTABLES_PATH}")
  message(STATUS "  Validation:    ${${project_name_prefix}_VALIDATION_PATH}")
  message(STATUS "  Test:          ${${project_name_prefix}_TEST_PATH}")
  message(STATUS "  CMake Modules: ${${project_name_prefix}_CMAKE_MODULE_PATH}")
  message(STATUS "")
  message(STATUS "Build Options")
  message(STATUS "  Build Tests:      ${BUILD_TESTS}")
  message(STATUS "  Code Coverage:    ${ENABLE_COVERAGE}")

  if(ENABLE_COVERAGE)
    message(STATUS "  Coverage Target:  ${COVERAGE_TARGET_PERCENT}% line coverage")
    message(STATUS "  Coverage Tool:    ${COVERAGE_TOOL}")
  endif()

  message(STATUS "-----------------------------------------------------------------------------")
  message(STATUS "")
endfunction()

# =============================================================================
# Print Configuration Summary (Automatic)
# =============================================================================
print_project_summary(${PROJECT_NAME_PREFIX})

# =============================================================================
# Add Subdirectories (Automatic)
# =============================================================================

add_subdirectory(${${PROJECT_NAME_PREFIX}_DEPENDENCY_PATH})
add_subdirectory(${${PROJECT_NAME_PREFIX}_LIBRARY_PATH})
add_subdirectory(${${PROJECT_NAME_PREFIX}_VALIDATION_PATH})
if(BUILD_TESTS)
  add_subdirectory(${${PROJECT_NAME_PREFIX}_TEST_PATH})
endif()
add_subdirectory(${${PROJECT_NAME_PREFIX}_EXECUTABLES_PATH})
