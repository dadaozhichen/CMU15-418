# Problem 5: BLAS saxpy
cmu418_compile_ispc(${CMAKE_CURRENT_SOURCE_DIR}/saxpy.ispc
                    ISPC_OBJ ISPC_HEADER -O3)

add_executable(saxpy
  main.cpp
  saxpySerial.cpp
  saxpyStreaming.cpp
  ${PROJECT_SOURCE_DIR}/common/tasksys.cpp
  ${ISPC_OBJ}
  ${ISPC_HEADER})

target_include_directories(saxpy PRIVATE
  ${PROJECT_SOURCE_DIR}/common
  ${CMAKE_CURRENT_BINARY_DIR}/ispc)

# -msse4.1 is for the _mm_stream_* intrinsics used in the extra-credit part.
target_compile_options(saxpy PRIVATE -Wall -msse4.1 -DNDEBUG)
target_link_libraries(saxpy PRIVATE Threads::Threads m)
