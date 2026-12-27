cmake_minimum_required(VERSION 3.15)

project(endstone LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (UNIX AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR
        "Endstone: Clang is required on Linux, but CMake detected ${CMAKE_CXX_COMPILER_ID}. "
        "Reconfigure with CC=clang and CXX=clang++."
    )
endif ()

# Endstone header-only API
add_subdirectory(include)
if (NOT CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    return()
endif ()

# Compiler Check
if (WIN32)
    if (NOT (CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC"))
        message(FATAL_ERROR
            "Endstone: clang-cl is required on Windows, but CMake detected ${CMAKE_CXX_COMPILER_ID} "
            "(frontend variant: ${CMAKE_CXX_COMPILER_FRONTEND_VARIANT}). "
            "Install LLVM/Clang and reconfigure with CC=clang-cl and CXX=clang-cl."
        )
    endif ()
    if (CMAKE_VERSION VERSION_LESS 3.29)
        message(FATAL_ERROR "Endstone: CMake 3.29 or newer is required on Windows to link with lld-link.")
    endif ()
    # Link with the LLVM linker (lld-link) instead of the MSVC linker
    set(CMAKE_LINKER_TYPE LLD)
    # CMake cannot scan for C++20 module imports with clang-cl; Endstone uses no
    # modules, so disable scanning to avoid a hard configure error.
    set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
elseif (UNIX)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
else ()
    message(FATAL_ERROR "Endstone: ${CMAKE_SYSTEM_NAME} (${CMAKE_SYSTEM_PROCESSOR}) is not supported")
endif ()

if (NOT CMAKE_GENERATOR MATCHES "^Ninja")
    message(FATAL_ERROR "Endstone: Ninja is required as the CMake generator. Reconfigure with -G Ninja.")
endif ()

# Options
option(CODE_COVERAGE "Enable code coverage reporting" OFF)
option(ENDSTONE_SEPARATE_DEBUG_INFO "Separate debug info into .dbg files on Linux using objcopy" OFF)

if (CODE_COVERAGE AND UNIX)
    add_compile_options(-g --coverage)
    add_link_options(--coverage)
endif ()

# TODO: go back to the Conan package once a pybind11 release supports the stable ABI
include(FetchContent)
set(PYBIND11_FINDPYTHON ON)
FetchContent_Declare(
        pybind11
        URL https://github.com/pybind/pybind11/archive/a348fd5f377ac8c89591b826122ce9720a4dbf99.tar.gz
        URL_HASH SHA256=583239306902a882fb82f8c637d15826d8d74b7153bfd4375cb7c95747da4278
        SYSTEM
        OVERRIDE_FIND_PACKAGE
)
FetchContent_MakeAvailable(pybind11)

# Implementations
add_subdirectory(src/endstone/python)
add_subdirectory(src/bedrock)
add_subdirectory(src/endstone/core)
add_subdirectory(src/endstone/runtime)

# Test
if (NOT BUILD_TESTING STREQUAL OFF)
    enable_testing()

    find_package(GTest REQUIRED)
    include(GoogleTest)
    add_subdirectory(tests)
endif ()
