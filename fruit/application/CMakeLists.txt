set(APP_TARGET ${PROJECT_NAME}_demo)

set(APP_SOURCES
  demo/main.cpp
)

add_executable(${APP_TARGET} ${APP_SOURCES})

target_link_libraries(${APP_TARGET}
  PRIVATE
  ${PROJECT_NAME}
)

if(ENABLE_COVERAGE)
  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    target_compile_options(${PROJECT_NAME} PRIVATE --coverage -g -O0)
    target_link_options(${APP_TARGET} PRIVATE --coverage)
  endif()
endif()

set_target_properties(${APP_TARGET} PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

message(STATUS "")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "Application Configuration")
message(STATUS "")
message(STATUS "Executable")
message(STATUS "  Target:  ${APP_TARGET}")
message(STATUS "  Sources: ${APP_SOURCES}")
message(STATUS "  Output:  ${CMAKE_BINARY_DIR}/bin")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "")
