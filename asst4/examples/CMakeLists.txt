# Small standalone MPI example (not part of the assignment itself).
add_executable(tutorial
  main.cpp
  sqrt3.cpp)

target_include_directories(tutorial PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(tutorial PRIVATE -Wall -Wextra)
target_link_libraries(tutorial PRIVATE MPI::MPI_CXX m)
