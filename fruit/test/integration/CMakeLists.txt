set(INTEGRATION_TEST_SOURCES
  full_system.cpp
)

create_test_executable(integration_tests "Integration"
  SOURCES ${INTEGRATION_TEST_SOURCES}
)

message(STATUS "  Integration tests: ${PROJECT_NAME}_integration_tests")
