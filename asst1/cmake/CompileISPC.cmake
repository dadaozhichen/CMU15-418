# Compile one .ispc file into an object file plus a generated C++ header.
#
#   cmu418_compile_ispc(<source.ispc> <obj_var> <header_var>
#                       [TARGET <ispc-target>] [extra ispc flags...])
#
# Example:
#   cmu418_compile_ispc(${CMAKE_CURRENT_SOURCE_DIR}/foo.ispc OBJ HDR
#                       TARGET avx1-i32x8 -O3)
#
# TARGET defaults to the global ISPC_TARGET cache variable.
# The caller must add both returned files to its target's source list, and add
# <current binary dir>/ispc to its include directories.
function(cmu418_compile_ispc ispc_source obj_var header_var)
  cmake_parse_arguments(ARG "" "TARGET" "" ${ARGN})
  if(NOT ARG_TARGET)
    set(ARG_TARGET ${ISPC_TARGET})
  endif()

  get_filename_component(_name ${ispc_source} NAME_WE)  # foo.ispc -> foo
  set(_dir ${CMAKE_CURRENT_BINARY_DIR}/ispc)
  set(_obj ${_dir}/${_name}_ispc.o)
  set(_hdr ${_dir}/${_name}_ispc.h)

  add_custom_command(
    OUTPUT ${_obj} ${_hdr}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${_dir}
    COMMAND ${ISPC_EXECUTABLE}
            --target=${ARG_TARGET} --arch=x86-64
            ${ARG_UNPARSED_ARGUMENTS}
            ${ispc_source}
            -o ${_obj}
            -h ${_hdr}
    DEPENDS ${ispc_source}
    COMMENT "ispc ${ispc_source}"
    VERBATIM)

  set(${obj_var} ${_obj} PARENT_SCOPE)
  set(${header_var} ${_hdr} PARENT_SCOPE)
endfunction()
