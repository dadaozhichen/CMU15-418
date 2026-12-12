cmake_minimum_required(VERSION 3.20)
project(cmu15418_asst4 LANGUAGES CXX)

# Emit build/compile_commands.json for clangd and other tooling.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# This is a performance assignment: Release (-O3) is the default.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type (Release is what you want)" FORCE)
endif()

find_package(OpenMP REQUIRED)

# ---------------------------------------------------------------------------
# MPI is what this assignment is about. The original Makefile used mpic++;
# MPICH or OpenMPI both work. Install one of them with:
#
#   sudo apt install mpich libmpich-dev      # what install-deps.sh uses
#   sudo apt install openmpi-bin libopenmpi-dev
# ---------------------------------------------------------------------------
find_package(MPI COMPONENTS CXX)

if(MPI_CXX_FOUND)
  add_subdirectory(code)
  add_subdirectory(examples)
else()
  message(WARNING
    "No MPI C++ compiler was found: skipping code/ and examples/.\n"
    "Install MPICH or OpenMPI, then re-run cmake.")
endif()

# Replaces the old top-level `make handin`.
file(GLOB HANDIN_FILES RELATIVE ${PROJECT_SOURCE_DIR}
  code/*.h code/*.cpp code/CMakeLists.txt)

add_custom_target(handin
  COMMAND ${CMAKE_COMMAND} -E tar cvf handin.tar ${HANDIN_FILES}
  WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
  COMMENT "Creating handin.tar"
  VERBATIM)
