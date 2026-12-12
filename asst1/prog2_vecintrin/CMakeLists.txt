# Problem 2: SIMD intrinsics simulation (vrun)
add_executable(vrun
  main.cpp
  functions.cpp
  CMU418intrin.cpp
  logger.cpp)

target_include_directories(vrun PRIVATE ${PROJECT_SOURCE_DIR}/common)
target_compile_options(vrun PRIVATE -Wall)
