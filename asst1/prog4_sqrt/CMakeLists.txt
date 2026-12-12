# Problem 4: Iterative square root with ISPC
cmu418_compile_ispc(${CMAKE_CURRENT_SOURCE_DIR}/sqrt.ispc
                    ISPC_OBJ ISPC_HEADER -O2)

add_executable(sqrt
  main.cpp
  sqrtSerial.cpp
  data.cpp
  ${PROJECT_SOURCE_DIR}/common/ppm.cpp
  ${PROJECT_SOURCE_DIR}/common/tasksys.cpp
  ${ISPC_OBJ}
  ${ISPC_HEADER})

target_include_directories(sqrt PRIVATE
  ${PROJECT_SOURCE_DIR}/common
  ${CMAKE_CURRENT_BINARY_DIR}/ispc)

target_compile_options(sqrt PRIVATE -Wall)
target_link_libraries(sqrt PRIVATE Threads::Threads m)
