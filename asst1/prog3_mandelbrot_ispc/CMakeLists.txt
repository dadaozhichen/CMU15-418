# Problem 3: Mandelbrot with ISPC (SIMD gangs + tasks)

# Use avx1 for this file: it has no FMA, so the ISPC image matches the -O3 C++
# reference bit-for-bit. With avx2/FMA a handful of boundary pixels differ
# slightly and main.cpp prints "ISPC output differs from sequential output".
# (This matches the target used by the original Makefile.)
set(PROG3_ISPC_TARGET "avx1-i32x8" CACHE STRING
    "ISPC target for mandelbrot.ispc (avx1 avoids FMA rounding differences)")

cmu418_compile_ispc(${CMAKE_CURRENT_SOURCE_DIR}/mandelbrot.ispc
                    ISPC_OBJ ISPC_HEADER TARGET ${PROG3_ISPC_TARGET} -O2)

add_executable(mandelbrot_ispc
  main.cpp
  mandelbrotSerial.cpp
  ${PROJECT_SOURCE_DIR}/common/ppm.cpp
  ${PROJECT_SOURCE_DIR}/common/tasksys.cpp
  ${ISPC_OBJ}
  ${ISPC_HEADER})

target_include_directories(mandelbrot_ispc PRIVATE
  ${PROJECT_SOURCE_DIR}/common
  ${CMAKE_CURRENT_BINARY_DIR}/ispc)

target_compile_options(mandelbrot_ispc PRIVATE -Wall)
target_link_libraries(mandelbrot_ispc PRIVATE Threads::Threads m)
