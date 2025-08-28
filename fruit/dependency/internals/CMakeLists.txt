# =============================================================================
# Internal Dependencies Management (Git Submodules)
# =============================================================================

find_package(Git QUIET)

if(NOT GIT_FOUND)
  message(WARNING "Git not found. Submodules will not be automatically managed")
endif()

# =============================================================================
# Git Submodule Management Function
# =============================================================================
function(manage_git_submodule NAME DESCRIPTION URL BRANCH)
  message(STATUS "  ${NAME}: ${DESCRIPTION}")

  set(SUBMODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/${NAME}")

  if(GIT_FOUND AND NOT EXISTS "${SUBMODULE_PATH}/.git")
    message(STATUS "    Initializing submodule ${NAME}...")

    file(RELATIVE_PATH SUBMODULE_REL_PATH ${CMAKE_SOURCE_DIR} ${SUBMODULE_PATH})

    # Check if submodule exists in .gitmodules
    execute_process(
      COMMAND ${GIT_EXECUTABLE} config --file .gitmodules --get submodule.${SUBMODULE_REL_PATH}.url
      WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
      RESULT_VARIABLE SUBMODULE_EXISTS
      OUTPUT_QUIET
      ERROR_QUIET
    )

    if(SUBMODULE_EXISTS EQUAL 0)
      # Submodule exists, just update it
      execute_process(
        COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive ${SUBMODULE_REL_PATH}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE GIT_RESULT
        OUTPUT_QUIET
      )
    else()
      # Add new submodule
      execute_process(
        COMMAND ${GIT_EXECUTABLE} submodule add -b ${BRANCH} ${URL} ${SUBMODULE_REL_PATH}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE GIT_RESULT
        OUTPUT_QUIET
      )
    endif()
  endif()

  if(EXISTS ${SUBMODULE_PATH}/CMakeLists.txt)
    add_subdirectory(${NAME})
  else()
    message(WARNING "    ${NAME} not found at ${SUBMODULE_PATH}")
  endif()
endfunction()

# =============================================================================
# Configuration Summary
# =============================================================================
message(STATUS "")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "Internal Dependencies Configuration (Git Submodules)")
message(STATUS "")
message(STATUS "Dependencies")

# Add internal dependencies with Git submodule management
manage_git_submodule(
  spdlog
  "Logging library"
  "https://github.com/gabime/spdlog.git"
  "v1.x"
)

message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "")