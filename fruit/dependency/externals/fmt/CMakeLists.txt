# =============================================================================
# fmt Library Configuration
# =============================================================================

add_external_dependency(
  fmt
  https://github.com/fmtlib/fmt.git
  10.2.1
  "Format library"
  BUILD_OPTIONS
  "FMT_DOC OFF"
  "FMT_TEST OFF"
  "FMT_INSTALL OFF"
)
