# =============================================================================
# Library Configuration
# =============================================================================

# =============================================================================
# Source Files
# =============================================================================
set(LIBRARY_SOURCES
  source/core/hello.cpp
  source/utils/math.cpp
)

set(LIBRARY_DEPENDENCIES
  fmt::fmt
  nlohmann_json::nlohmann_json
)

# =============================================================================
# Create Library Target
# =============================================================================
add_library(${PROJECT_NAME} STATIC
  ${LIBRARY_SOURCES}
)

add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# =============================================================================
# Target Properties
# =============================================================================
target_include_directories(${PROJECT_NAME}
  PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_${CMAKE_CXX_STANDARD})

if(ENABLE_COVERAGE)
  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    target_compile_options(${PROJECT_NAME} PRIVATE --coverage -g -O0)
    target_link_options(${PROJECT_NAME} PRIVATE --coverage)
  endif()
endif()

# =============================================================================
# Target Dependencies
# =============================================================================
target_link_libraries(${PROJECT_NAME}
  PRIVATE
  ${LIBRARY_DEPENDENCIES}
)

# =============================================================================
# Installation Rules
# =============================================================================
include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)

# =============================================================================
# Configuration Summary
# =============================================================================
message(STATUS "")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "Library Configuration for ${PROJECT_NAME}")
message(STATUS "")
message(STATUS "Library Settings")
message(STATUS "  Target Name:   ${PROJECT_NAME}")
message(STATUS "  Library Type:  STATIC")
message(STATUS "  Include Path:  ${CMAKE_CURRENT_SOURCE_DIR}/include")
message(STATUS "  Source Files:  ${LIBRARY_SOURCES}")
message(STATUS "")
message(STATUS "Dependencies")
message(STATUS "  ${LIBRARY_DEPENDENCIES}")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "")
