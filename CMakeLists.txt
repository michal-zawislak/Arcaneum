cmake_minimum_required(VERSION 4.5.1)

# --- Project options ---

option(ARCANEUM_BUILD_TESTS "Build the unit tests (selects the 'tests' vcpkg feature)" ON)

if(ARCANEUM_BUILD_TESTS)
    list(APPEND VCPKG_MANIFEST_FEATURES "tests")
endif()

# --- Project ---

project(Arcaneum
    VERSION 0.1.0
    DESCRIPTION "Desktop app for Game Masters who prepare tabletop Role-Playing Games"
    LANGUAGES CXX
)

# --- Settings ---

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# --- Project configuration ---

find_package(mz-cmake-helpers CONFIG REQUIRED)

mz_add_coverage_configuration()
mz_configure_output_layout()
include(FormatCheck)

# --- Subdirectories ---

add_subdirectory(src)
add_subdirectory(apps/arcaneum)

if(ARCANEUM_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
