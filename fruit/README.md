# C++ Ultimate Boilerplate

A modern, production-ready C++ project template with comprehensive build configuration, testing, and quality assurance tools.

## Features

- **Modern CMake** (3.16+) with modular configuration
- **Cross-platform support** (Windows, Linux, macOS)
- **Automated dependency management** (FetchContent + Git submodules)
- **Comprehensive testing** with Catch2 framework
- **Code coverage** reporting with configurable thresholds
- **Code quality tools** (clang-format, clang-tidy)
- **Automatic validation** and testing in build pipeline

## Project Structure

```bash
project_name/
├── library/            # Core library implementation
│   ├── include/        # Public headers
│   └── source/         # Implementation files
├── dependency/         # Dependency management
│   ├── externals/      # External dependencies (FetchContent)
│   └── internals/      # Internal dependencies (Git submodules)
├── test/              # Test suite
│   ├── unit/          # Unit tests
│   └── integration/   # Integration tests
├── validation/        # Code quality tools configuration
├── application/       # Demo executable
└── build/            # Build output (generated)
```

## Requirements

- CMake 3.16 or higher
- C++17 compatible compiler:
  - GCC 7.0+
  - Clang 5.0+
  - MSVC 2017+
- Optional tools:
  - clang-format (code formatting)
  - clang-tidy (static analysis)
  - gcovr (coverage reports)

## Quick Start

### Building the Project

```bash
# Clone repository with submodules
git clone --recursive https://github.com/yourusername/cpp-ultimate-boilerplate.git
cd cpp-ultimate-boilerplate/fruit

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build the project
cmake --build .

# Run tests
ctest --output-on-failure
```

### Configuration Options

| Option | Default | Description |
|--------|---------|-------------|
| `BUILD_TESTS` | ON | Build test suite |
| `ENABLE_COVERAGE` | ON | Enable code coverage |
| `ENFORCE_VALIDATION` | ON | Enforce code validation before build |
| `COVERAGE_TARGET_PERCENT` | 80 | Target coverage percentage |
| `CMAKE_BUILD_TYPE` | Release | Build configuration (Debug/Release) |

Example with custom options:

```bash
cmake .. -DBUILD_TESTS=ON -DENABLE_COVERAGE=ON -DCMAKE_BUILD_TYPE=Debug
```

## Build Targets

### Main Targets

- `cpp_ultimate_boilerplate` - Static library
- `cpp_ultimate_boilerplate_demo` - Demo application

### Test Targets

- `run_tests` - Run all tests
- `coverage` - Generate HTML/XML/Text coverage reports
- `coverage_check` - Verify coverage meets threshold
- `coverage_quick` - Quick coverage summary

### Validation Targets

- `format-check` - Check code formatting
- `format-fix` - Auto-fix formatting issues
- `lint-check` - Run static analysis
- `validate` - Run all validation checks

## Dependencies

### External Dependencies (FetchContent)

- [fmt](https://github.com/fmtlib/fmt) (10.2.1) - Modern formatting library
- [nlohmann/json](https://github.com/nlohmann/json) (3.11.3) - JSON for Modern C++
- [Catch2](https://github.com/catchorg/Catch2) (3.5.2) - Testing framework

### Internal Dependencies (Git Submodules)

- [spdlog](https://github.com/gabime/spdlog) (v1.x) - Fast logging library

## Testing

The project uses Catch2 for testing with automatic test discovery:

```bash
# Run all tests
make run_tests

# Or using CTest directly
ctest --output-on-failure

# Run specific test
ctest -R unit_tests
```

### Code Coverage

Generate coverage reports (requires gcovr):

```bash
# Full HTML report
make coverage
# Open: build/coverage/index.html

# Quick terminal summary
make coverage_quick

# Check threshold (80% default)
make coverage_check
```

## Code Quality

### Formatting

```bash
# Check formatting
make format-check

# Auto-fix formatting
make format-fix
```

### Static Analysis

```bash
# Run clang-tidy
make lint-check

# Run all validations
make validate
```

## Library Usage

### Including in Your Project

```cpp
#include <cpp_ultimate_boilerplate/core/hello.hpp>
#include <cpp_ultimate_boilerplate/utils/math.hpp>

int main() {
    // Use core functionality
    cpp_ultimate_boilerplate::core::Hello hello;
    std::cout << hello.greet("World") << std::endl;

    // Use utility functions
    cpp_ultimate_boilerplate::utils::Math math;
    std::cout << "Sum: " << math.add(5, 3) << std::endl;

    return 0;
}
```

### Linking

```cmake
find_package(cpp_ultimate_boilerplate REQUIRED)
target_link_libraries(your_target PRIVATE cpp_ultimate_boilerplate::cpp_ultimate_boilerplate)
```

## Advanced Configuration

### Compiler Flags

Customize warning flags via CMake cache variables:

- `GCC_WARNING_FLAGS` - GCC compiler warnings
- `CLANG_WARNING_FLAGS` - Clang compiler warnings
- `MSVC_WARNING_FLAGS` - MSVC compiler warnings

### Debug/Release Flags

- `GCC_DEBUG_FLAGS` / `GCC_RELEASE_FLAGS`
- `CLANG_DEBUG_FLAGS` / `CLANG_RELEASE_FLAGS`
- `MSVC_DEBUG_FLAGS` / `MSVC_RELEASE_FLAGS`

## Contributing

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/amazing-feature`)
3. Ensure all tests pass and coverage meets threshold
4. Format your code (`make format-fix`)
5. Pass all validation checks (`make validate`)
6. Commit your changes
7. Push to the branch
8. Open a Pull Request

## License

This project is dual-licensed:

- MIT License for non-commercial use
- HolyGround License for commercial use

See LICENSE file for details.

## Acknowledgments

Built with modern C++ best practices and leveraging excellent open-source tools and libraries.
