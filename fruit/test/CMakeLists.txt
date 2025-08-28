enable_testing()

function(create_test_executable TARGET_NAME TEST_TYPE)
  set(options "")
  set(oneValueArgs "")
  set(multiValueArgs SOURCES)
  cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

  set(TEST_TARGET ${PROJECT_NAME}_${TARGET_NAME})
  add_executable(${TEST_TARGET} ${ARG_SOURCES})
  target_link_libraries(${TEST_TARGET}
    PRIVATE
    ${PROJECT_NAME}
    Catch2::Catch2WithMain
  )

  if(ENABLE_COVERAGE)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
      target_compile_options(${TEST_TARGET} PRIVATE --coverage -g -O0)
      target_link_options(${TEST_TARGET} PRIVATE --coverage)
    endif()
  endif()

  target_include_directories(${TEST_TARGET}
    PRIVATE
    ${CMAKE_SOURCE_DIR}/library/include
  )

  include(CTest)
  add_test(NAME ${TEST_TARGET} COMMAND ${TEST_TARGET})
  set(${PROJECT_NAME}_${TARGET_NAME} ${TEST_TARGET} PARENT_SCOPE)
endfunction()

add_subdirectory(unit)
add_subdirectory(integration)
add_custom_target(run_tests
  COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
  DEPENDS
  ${PROJECT_NAME}_unit_tests
  ${PROJECT_NAME}_integration_tests
  COMMENT "Running all tests..."
)

if(ENABLE_COVERAGE)
  find_program(GCOVR_EXECUTABLE gcovr)

  if(GCOVR_EXECUTABLE)
    set(COVERAGE_OUTPUT_DIR "${CMAKE_BINARY_DIR}/coverage")
    set(COVERAGE_HTML_FILE "${COVERAGE_OUTPUT_DIR}/index.html")
    set(COVERAGE_XML_FILE "${COVERAGE_OUTPUT_DIR}/coverage.xml")
    set(COVERAGE_TEXT_FILE "${COVERAGE_OUTPUT_DIR}/coverage.txt")
    file(MAKE_DIRECTORY ${COVERAGE_OUTPUT_DIR})

    set(COVERAGE_COMMON_ARGS
      --root ${CMAKE_SOURCE_DIR}
      --filter '${CMAKE_SOURCE_DIR}/library/.*'
      --exclude-directories '${CMAKE_SOURCE_DIR}/test'
      --exclude-directories '${CMAKE_SOURCE_DIR}/dependency'
      --exclude-directories '${CMAKE_SOURCE_DIR}/application'
      --exclude-directories '${CMAKE_BINARY_DIR}/_deps'
      --exclude '.*test.*'
      --exclude '.*_deps.*'
      --exclude '.*external.*'
      --exclude '.*_test\\.cpp'
      --gcov-ignore-errors no_working_dir_found
      --txt-metric branch
    )
    add_custom_target(coverage
      COMMAND ${CMAKE_COMMAND} -E echo "=== Generating Code Coverage Report ==="
      COMMAND ${GCOVR_EXECUTABLE}
      ${COVERAGE_COMMON_ARGS}
      --html --html-details
      --output ${COVERAGE_HTML_FILE}
      --xml --xml-pretty
      --output ${COVERAGE_XML_FILE}
      --txt
      --output ${COVERAGE_TEXT_FILE}
      --print-summary
      --sort-percentage
      COMMAND ${CMAKE_COMMAND} -E echo ""
      COMMAND ${CMAKE_COMMAND} -E echo "Coverage reports generated:"
      COMMAND ${CMAKE_COMMAND} -E echo "  HTML: ${COVERAGE_HTML_FILE}"
      COMMAND ${CMAKE_COMMAND} -E echo "  XML:  ${COVERAGE_XML_FILE}"
      COMMAND ${CMAKE_COMMAND} -E echo "  Text: ${COVERAGE_TEXT_FILE}"
      COMMAND ${CMAKE_COMMAND} -E echo ""
      DEPENDS run_tests
      COMMENT "Generating comprehensive code coverage report..."
      WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )

    add_custom_target(coverage_check
      COMMAND ${CMAKE_COMMAND} -E echo "=== Checking Coverage Threshold (${COVERAGE_TARGET_PERCENT}%) ==="
      COMMAND ${GCOVR_EXECUTABLE}
      ${COVERAGE_COMMON_ARGS}
      --print-summary
      --fail-under-line ${COVERAGE_TARGET_PERCENT}
      COMMAND ${CMAKE_COMMAND} -E echo ""
      COMMAND ${CMAKE_COMMAND} -E echo "✅ Coverage threshold (${COVERAGE_TARGET_PERCENT}%) met!"
      DEPENDS run_tests
      COMMENT "Checking if coverage meets ${COVERAGE_TARGET_PERCENT}% threshold..."
      WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
    add_custom_target(coverage_quick
      COMMAND ${GCOVR_EXECUTABLE}
      ${COVERAGE_COMMON_ARGS}
      --print-summary
      DEPENDS run_tests
      COMMENT "Generating quick coverage summary..."
      WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
  endif()
endif()

option(RUN_TESTS_POST_BUILD "Run tests automatically after build" ON)

if(RUN_TESTS_POST_BUILD)
  add_custom_target(post_build_tests ALL
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS
    ${PROJECT_NAME}_unit_tests
    ${PROJECT_NAME}_integration_tests
    COMMENT "Executing tests after build..."
  )

  if(ENABLE_COVERAGE)
    option(CHECK_COVERAGE_POST_BUILD "Check coverage threshold after build" ON)

    if(CHECK_COVERAGE_POST_BUILD AND TARGET coverage_check)
      add_custom_command(TARGET post_build_tests POST_BUILD
        COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target coverage_quick
        COMMENT "Checking code coverage post-build..."
      )
    endif()
  endif()
endif()

message(STATUS "")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "Test System Configuration")
message(STATUS "")
message(STATUS "Testing")
message(STATUS "  Framework: Catch2")
message(STATUS "  Targets:   unit_tests, integration_tests")

if(ENABLE_COVERAGE)
  message(STATUS "")
  message(STATUS "Coverage")
  message(STATUS "  Tool:      ${GCOVR_EXECUTABLE}")
  message(STATUS "  Threshold: ${COVERAGE_TARGET_PERCENT}%")

  if(GCOVR_EXECUTABLE)
    message(STATUS "")
    message(STATUS "Targets")
    message(STATUS "  coverage:       Generate HTML/XML/Text reports")
    message(STATUS "  coverage_check: Verify ${COVERAGE_TARGET_PERCENT}% threshold")
    message(STATUS "  coverage_quick: Quick summary")
  endif()
endif()

if(RUN_TESTS_POST_BUILD)
  message(STATUS "")
  message(STATUS "Post-Build")
  message(STATUS "  Run Tests: Enabled")

  if(CHECK_COVERAGE_POST_BUILD AND ENABLE_COVERAGE)
    message(STATUS "  Check Coverage: Enabled")
  endif()
endif()

message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "")
