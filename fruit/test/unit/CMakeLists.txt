set(UNIT_TEST_SOURCES
  core/hello.cpp
  utils/math.cpp
)

create_test_executable(unit_tests "Unit"
  SOURCES ${UNIT_TEST_SOURCES}
)

message(STATUS "  Unit tests: ${PROJECT_NAME}_unit_tests")
