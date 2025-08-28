# =============================================================================
# nlohmann_json Library Configuration
# =============================================================================

add_external_dependency(
  nlohmann_json
  https://github.com/nlohmann/json.git
  v3.11.3
  "JSON library (nlohmann)"
  BUILD_OPTIONS
  "JSON_BuildTests OFF"
  "JSON_Install OFF"
  "JSON_MultipleHeaders OFF"
)
