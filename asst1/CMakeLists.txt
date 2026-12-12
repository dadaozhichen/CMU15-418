cmake_minimum_required(VERSION 3.20)
project(cmu15418_asst1 LANGUAGES CXX)

# Emit build/compile_commands.json for clangd and other tooling.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# The starter code only needs a C++ compiler and pthreads.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# These programs are all about performance, so Release (-O3) is the default.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type (Release is what you want)" FORCE)
endif()

find_package(Threads REQUIRED)

# ---------------------------------------------------------------------------
# ISPC (needed by Problems 3, 4 and 5)
#
# The course cluster ships ispc 1.18.1. If ispc is not on PATH, pass its
# location explicitly:
#
#   cmake -B build -DISPC_EXECUTABLE=/path/to/ispc
# ---------------------------------------------------------------------------
set(ISPC_TARGET "avx2-i32x8" CACHE STRING
    "ISPC --target: 8-wide AVX2, use sse4-i32x4 on SSE-only machines")
find_program(ISPC_EXECUTABLE NAMES ispc
             HINTS $ENV{HOME}/.local/opt/ispc-v1.18.1-linux/bin
             DOC "Path to the ISPC compiler")

include(cmake/CompileISPC.cmake)

add_subdirectory(prog1_mandelbrot_threads)
add_subdirectory(prog2_vecintrin)

if(ISPC_EXECUTABLE)
  add_subdirectory(prog3_mandelbrot_ispc)
  add_subdirectory(prog4_sqrt)
  add_subdirectory(prog5_saxpy)
else()
  message(WARNING
    "ispc was not found: skipping prog3_mandelbrot_ispc, prog4_sqrt and "
    "prog5_saxpy.\n"
    "Install ispc (https://ispc.github.io/downloads.html) or re-run cmake "
    "with -DISPC_EXECUTABLE=/path/to/ispc.")
endif()

# Replaces the old top-level `make handin.tgz`.
add_custom_target(handin
  COMMAND ${CMAKE_COMMAND} -E tar czvf handin.tgz
          prog1_mandelbrot_threads/mandelbrot.cpp
          prog2_vecintrin/functions.cpp
          prog3_mandelbrot_ispc/mandelbrot.ispc
          prog4_sqrt/data.cpp
          prog5_saxpy/saxpyStreaming.cpp
  WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
  COMMENT "Creating handin.tgz"
  VERBATIM)
