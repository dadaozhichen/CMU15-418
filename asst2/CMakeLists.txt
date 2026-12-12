cmake_minimum_required(VERSION 3.20)

# The original Makefiles were pinned to the course cluster (CUDA 11.7 /
# compute_61 / g++-11). Pick the architecture before project() so every CUDA
# target inherits it; this machine's GTX 1650 Ti is compute capability 7.5,
# and CUDA >= 13 no longer supports 6.1. On the cluster override it with:
#
#   cmake -B build -DCMAKE_CUDA_ARCHITECTURES=61
set(CMAKE_CUDA_ARCHITECTURES 75 CACHE STRING
    "CUDA architectures to generate code for")

project(cmu15418_asst2 LANGUAGES CXX CUDA)

# Emit build/compile_commands.json for clangd and other tooling.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)

# These programs are all about performance, so Release (-O3) is the default.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type (Release is what you want)" FORCE)
endif()

find_package(CUDAToolkit REQUIRED)

add_subdirectory(saxpy)
add_subdirectory(scan)

# ---------------------------------------------------------------------------
# GLUT is only used by render/ (the interactive viewer). saxpy and scan do not
# need it, but render/main.cpp includes GLUT headers even in benchmark mode,
# so the whole render target is skipped when GLUT is missing.
#
#   sudo apt install freeglut3-dev
# ---------------------------------------------------------------------------
find_package(GLUT)

if(GLUT_FOUND)
  add_subdirectory(render)
else()
  message(WARNING
    "GLUT was not found: skipping the render target (saxpy and scan still "
    "build).\n"
    "Install freeglut (e.g. 'sudo apt install freeglut3-dev') and re-run "
    "cmake to build the renderer.")
endif()

# Replaces the old top-level `make handin.tgz`.
file(GLOB HANDIN_FILES RELATIVE ${PROJECT_SOURCE_DIR}
  CMakeLists.txt
  saxpy/*.h saxpy/*.cpp saxpy/*.cu saxpy/CMakeLists.txt
  scan/*.h scan/*.cpp scan/*.cu scan/CMakeLists.txt
  render/*.h render/*.cpp render/*.cu render/*.cu_inl render/CMakeLists.txt)

add_custom_target(handin
  COMMAND ${CMAKE_COMMAND} -E tar czvf handin.tgz ${HANDIN_FILES}
  WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
  COMMENT "Creating handin.tgz"
  VERBATIM)
