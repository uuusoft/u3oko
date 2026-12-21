# author      Erashov Anton erashov2026@proton.me
# date        12.09.2024
# copyright   Erashov A.I.
# file        u3-add-targert-lib-func.cmake

function(u3_add_target_lib)

  cmake_parse_arguments(
      U3_GVXX
      ""
      "TARGET_NAME;SOURCE_PATH"
      ""
      ${ARGN}
  )

  message(VERBOSE "+++ Add library ${U3_GVXX_TARGET_NAME}")
  message(VERBOSE "+++ U3_SHARED_COMPILE_DEF_CPP=${U3_SHARED_COMPILE_DEF_CPP}")
  message(VERBOSE "+++ U3_SHARED_COMPILE_OPTIONS_CPP=${U3_SHARED_COMPILE_OPTIONS_CPP}")
  message(VERBOSE "+++ U3_SELECTED_3RDLIBS_LIST=${U3_SELECTED_3RDLIBS_LIST}")
  message(VERBOSE "+++ U3_DEPENDENCY_TARGETS_LIST=${U3_DEPENDENCY_TARGETS_LIST}")

  file(TO_CMAKE_PATH "${U3_GVXX_SOURCE_PATH}" ${U3_GVXX_TARGET_NAME}-PATH)
  file(GLOB_RECURSE ${U3_GVXX_TARGET_NAME}-FILES "${${U3_GVXX_TARGET_NAME}-PATH}" "${${U3_GVXX_TARGET_NAME}-PATH}/*.cpp")

  add_library(${U3_GVXX_TARGET_NAME} STATIC ${${U3_GVXX_TARGET_NAME}-FILES})

  target_compile_definitions(
      ${U3_GVXX_TARGET_NAME}
      PUBLIC
      ${U3_SHARED_COMPILE_DEF_CPP}
  )

  target_compile_options(
      ${U3_GVXX_TARGET_NAME}
      PUBLIC
      ${U3_SHARED_COMPILE_OPTIONS_CPP} $<$<COMPILE_LANGUAGE:CXX>:${shared_cpp_compile_options}>
  )

  add_dependencies(
      ${U3_GVXX_TARGET_NAME}
      ${U3_SELECTED_3RDLIBS_LIST}
      ${U3_DEPENDENCY_TARGETS_LIST}
  )

endfunction(u3_add_target_lib)
