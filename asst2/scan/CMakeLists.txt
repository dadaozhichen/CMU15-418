# Part 2: CUDA scan / find_repeats
add_executable(cudaScan
  main.cpp
  scan.cu)

target_include_directories(cudaScan PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(cudaScan PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall>)
target_link_libraries(cudaScan PRIVATE CUDA::cudart)

# Keep ./cudaScan next to the sources: checker.pl invokes it from here, and the
# old Makefile put it here too.
add_custom_command(TARGET cudaScan POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:cudaScan>
          ${CMAKE_CURRENT_SOURCE_DIR}/cudaScan)

# Same as `make check_scan` / `make check_find_repeats`.
add_custom_target(check_scan
  COMMAND ./checker.pl scan
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  DEPENDS cudaScan
  USES_TERMINAL)

add_custom_target(check_find_repeats
  COMMAND ./checker.pl find_repeats
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  DEPENDS cudaScan
  USES_TERMINAL)
