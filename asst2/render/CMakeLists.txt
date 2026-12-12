# Part 3: CUDA circle renderer + interactive viewer
find_package(OpenGL REQUIRED)

add_executable(render
  main.cpp
  display.cpp
  benchmark.cpp
  refRenderer.cpp
  noise.cpp
  ppm.cpp
  sceneLoader.cpp
  cudaRenderer.cu)

target_include_directories(render PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(render PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall;-g>)
target_link_libraries(render PRIVATE CUDA::cudart OpenGL::GL GLUT::GLUT)

# Keep ./render next to the sources: checker.pl invokes it from here, and the
# old Makefile put it here too.
add_custom_command(TARGET render POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:render>
          ${CMAKE_CURRENT_SOURCE_DIR}/render)

# Same as `make check`.
add_custom_target(check_render
  COMMAND ./checker.pl
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  DEPENDS render
  USES_TERMINAL)
