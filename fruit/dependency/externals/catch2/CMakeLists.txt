# =============================================================================
# Catch2 Test Framework Configuration
# =============================================================================

add_external_dependency(
  Catch2
  https://github.com/catchorg/Catch2.git
  v3.5.2
  "Testing framework"
  BUILD_OPTIONS
  "CATCH_BUILD_TESTING OFF"
  "CATCH_INSTALL_DOCS OFF"
  "CATCH_INSTALL_EXTRAS OFF"
)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
