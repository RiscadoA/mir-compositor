cmake_minimum_required(VERSION 3.25.0)
project(mir-compositor VERSION 0.1.0)

# Define the executable and its source files
add_executable(mir-compositor
    src/main.cpp
)

# Set C++ standard
set_target_properties(mir-compositor PROPERTIES CXX_STANDARD 23)

# Find and link Miral and xkbcommon
include(FindPkgConfig)
pkg_check_modules(MIRAL miral REQUIRED IMPORTED_TARGET)
pkg_check_modules(XKBCOMMON xkbcommon REQUIRED IMPORTED_TARGET)
target_link_libraries(mir-compositor PUBLIC PkgConfig::MIRAL PkgConfig::XKBCOMMON)
