# Small standalone OpenMP examples (not part of the assignment itself).
foreach(example hello loop sqrt)
  add_executable(${example} ${example}.cpp)
  target_compile_options(${example} PRIVATE -Wall)
  target_link_libraries(${example} PRIVATE OpenMP::OpenMP_CXX m)
endforeach()
