cmake_minimum_required(VERSION 3.25.0)
project(mir-compositor VERSION 0.1.0)

# Define the executable and its source files
add_executable(mir-compositor
    src/main.cpp
    src/renderer_3d.cpp
    src/window_manager.cpp
    src/camera.cpp
)

# Set C++ standard
set_target_properties(mir-compositor PROPERTIES CXX_STANDARD 23)

# Find and link dependencies using pkg-config
include(FindPkgConfig)
pkg_check_modules(MIRAL miral REQUIRED IMPORTED_TARGET)
pkg_check_modules(MIRRENDERER mirrenderer REQUIRED IMPORTED_TARGET)
pkg_check_modules(MIRPLATFORM mirplatform REQUIRED IMPORTED_TARGET)
pkg_check_modules(XKBCOMMON xkbcommon REQUIRED IMPORTED_TARGET)
pkg_check_modules(EGL egl REQUIRED IMPORTED_TARGET)
pkg_check_modules(GLES2 glesv2 REQUIRED IMPORTED_TARGET)
pkg_check_modules(GLM glm REQUIRED IMPORTED_TARGET)
pkg_check_modules(BOOST boost REQUIRED IMPORTED_TARGET)
target_link_libraries(mir-compositor PUBLIC
    PkgConfig::MIRAL
    PkgConfig::MIRRENDERER
    PkgConfig::MIRPLATFORM
    PkgConfig::XKBCOMMON
    PkgConfig::EGL
    PkgConfig::GLES2
    PkgConfig::GLM
    PkgConfig::BOOST
)

