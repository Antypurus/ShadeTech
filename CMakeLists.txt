cmake_minimum_required(VERSION 3.28)
project(ShadeTech LANGUAGES C CXX)

# llvm can also ship dsymutil on other platforms, where it can't process the binaries
if (APPLE)
  find_program(DSYMUTIL_PROGRAM dsymutil)
endif()
if (DSYMUTIL_PROGRAM)
  foreach(lang C CXX)
    foreach(var LINK_EXECUTABLE CREATE_SHARED_LIBRARY)
      set(CMAKE_${lang}_${var} "${CMAKE_${lang}_${var}}" "${DSYMUTIL_PROGRAM} <TARGET>")
    endforeach()
  endforeach()
endif()

# C++ Basic Configuration
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# no c++ modules are used, scanning for them slows builds down & requires clang-scan-deps
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_COLOR_DIAGNOSTICS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_MINSIZEREL ${CMAKE_BINARY_DIR})
#enable simd and other features
if (CMAKE_CROSSCOMPILING)
    # the host's cpu features do not apply to the target (android, ios, ...)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    # using Clang
    SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -march=native")
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # using GCC
    SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -march=native")
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    # using Visual Studio C++
    SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} /arch:AVX2")
endif()

# CMake configs
include(CMake/Warnings.cmake)
include(CMake/Platform.cmake)
include(CMake/Vulkan.cmake)

# third party dependencies
if(ANDROID OR IOS)
    # addr2line/atos are not available on device
    set(CPPTRACE_GET_SYMBOLS_WITH_LIBDL ON)
elseif(NOT WIN32)
    set(CPPTRACE_GET_SYMBOLS_WITH_ADDR2LINE ON)
endif()
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
# use the same msvc runtime (/MD) as the rest of the project, gtest defaults to /MT
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(ThirdParty/cpptrace)
if(NOT ANDROID AND NOT IOS) # GLFW is desktop only
    add_subdirectory(ThirdParty/GLFW EXCLUDE_FROM_ALL)
endif()
add_subdirectory(ThirdParty/Catch2 EXCLUDE_FROM_ALL)
add_subdirectory(ThirdParty/googletest EXCLUDE_FROM_ALL)

# mainly code
add_subdirectory(ShadeTech)

# tests, enable_testing has to be called here for ctest to work from the build root
enable_testing()
add_subdirectory(tests)
