# Assignment 3: parallel wire routing with OpenMP
add_executable(wireroute
  wireroute.cpp
  validate.cpp)

target_include_directories(wireroute PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(wireroute PRIVATE -Wall -Wno-unknown-pragmas)
target_link_libraries(wireroute PRIVATE OpenMP::OpenMP_CXX m)

# wireroute reads inputs/... and writes outputs/... relative to the working
# directory, so keep a copy next to the sources like the old Makefile did.
# Run it from this directory:
#
#   ./wireroute -f inputs/debug/sample_8_8wires.txt -n 4 -m W -b 1
add_custom_command(TARGET wireroute POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:wireroute>
          ${CMAKE_CURRENT_SOURCE_DIR}/wireroute)
