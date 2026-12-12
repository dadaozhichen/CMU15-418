# Part 1: CUDA saxpy
add_executable(cudaSaxpy
  main.cpp
  saxpy.cu)

target_include_directories(cudaSaxpy PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(cudaSaxpy PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall>)
target_link_libraries(cudaSaxpy PRIVATE CUDA::cudart)

# Keep ./cudaSaxpy next to the sources, like the old Makefile did.
add_custom_command(TARGET cudaSaxpy POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:cudaSaxpy>
          ${CMAKE_CURRENT_SOURCE_DIR}/cudaSaxpy)
