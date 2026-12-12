# Problem 1: Mandelbrot with Pthreads
add_executable(mandelbrot
  main.cpp
  mandelbrot.cpp
  ${PROJECT_SOURCE_DIR}/common/ppm.cpp)

target_include_directories(mandelbrot PRIVATE ${PROJECT_SOURCE_DIR}/common)
target_compile_options(mandelbrot PRIVATE -Wall)
target_link_libraries(mandelbrot PRIVATE Threads::Threads m)
