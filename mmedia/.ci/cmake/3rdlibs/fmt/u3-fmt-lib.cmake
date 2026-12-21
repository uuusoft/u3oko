# author      Erashov Anton erashov2026@proton.me
# date        18.12.2026
# copyright   Erashov A.I.
# file        u3-fmt-lib.cmake

include("./.ci/cmake/3rdlibs/fmt/u3-fmt-lib-values.cmake")

set(U3_3RDLIB_NAME_FMT_UTIL ${U3_3RDLIB_NAME_FMT}-util)

u3_project_add(
    PROJECT_NAME ${U3_3RDLIB_NAME_FMT_UTIL}
    PROJECT_VERSION ${U3_3RDLIB_VER_FMT}
    BIN_URL ${U3_3RDLIB_ESRC_URL_FMT_BIN}
    NAME_BIN_MD5 U3_3RDLIB_FMT${U3_3RDLIB_VER_FMT_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}
    BIN_MD5 ${U3_3RDLIB_FMT${U3_3RDLIB_VER_FMT_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}}
    SRC_URL ${U3_3RDLIB_OSRC_URL_FMT}
    SRC_MD5 ${U3_3RDLIB_FMT_MD5}
    ESRC_URL ${U3_3RDLIB_ESRC_URL_FMT_SRC}
    ESRC_MD5 ${U3_3RDLIB_FMT_EXT_MD5}
    PATCH_CMD "echo"
    INSTALL_COMMAND "echo"
    USE_HTTP_FOR_ESRC FALSE
    BUILD_IN_SOURCE FALSE
    IT_CMAKE_PROJECT TRUE
    FORCE_COMPILE FALSE
    EXT_CMAKE_ARGS
    -DFMT_TEST=OFF
    -DFMT_INSTALL=OFF
)

ExternalProject_Get_Property(${U3_3RDLIB_NAME_FMT_UTIL} install_dir)

set(U3_INCLUDE_DIR_EXTLIB_FMT ${install_dir}/src/fmt-util/include)
#message(FATAL_ERROR "U3_INCLUDE_DIR_EXTLIB_FMT=${U3_INCLUDE_DIR_EXTLIB_FMT}")

if (NOT U3_GVXX_SOURCE_TYPE STREQUAL "U3_ADD_PROJECT_RESULT_BIN")

  set(U3_INSTALL_DIR_EXTLIB_FMT ${install_dir}/src/fmt-util-build/${U3_3RDLIB_FMT_FILE_NAME})
  set(U3_INSTALL_DIR_EXTLIB_FMTC ${install_dir}/src/fmt-util-build/${U3_3RDLIB_FMTC_FILE_NAME})
  set(U3_BIN_TEMP_FOLDER_EXTLIB_FMT "${install_dir}/~temp-fmt-util")

  #message(FATAL_ERROR "U3_BIN_TEMP_FOLDER_EXTLIB_FMT=${U3_BIN_TEMP_FOLDER_EXTLIB_FMT}")
  add_custom_command(
      TARGET ${U3_3RDLIB_NAME_FMT_UTIL}
      POST_BUILD
      COMMAND
      ${CMAKE_COMMAND} -E rm -Rf "${U3_BIN_TEMP_FOLDER_EXTLIB_FMT}"
      COMMAND
      ${CMAKE_COMMAND} -E make_directory "${U3_BIN_TEMP_FOLDER_EXTLIB_FMT}"
      COMMAND
      ${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/fmt-util/include/" "${U3_BIN_TEMP_FOLDER_EXTLIB_FMT}/include"
      COMMAND
      ${CMAKE_COMMAND} -E copy "${install_dir}/src/fmt-util-build/*.a" "${U3_BIN_TEMP_FOLDER_EXTLIB_FMT}"
      COMMAND
      ${CMAKE_COMMAND} -E chdir "${U3_BIN_TEMP_FOLDER_EXTLIB_FMT}" tar czvf "${install_dir}/../${U3_3RDLIB_NAME_FMT_BIN}" "./"
  )

else ()
  set(U3_INSTALL_DIR_EXTLIB_FMT ${install_dir}/src/fmt-util/${U3_3RDLIB_FMT_FILE_NAME})
  set(U3_INSTALL_DIR_EXTLIB_FMTC ${install_dir}/src/fmt-util/${U3_3RDLIB_FMTC_FILE_NAME})
endif ()

#u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_FMT} CONTENT "fmt")
#add_library(fmt-lib STATIC IMPORTED)
#set_target_properties(fmt-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_FMT})

#u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_FMTC} CONTENT "fmtc")
#add_library(fmtc-lib STATIC IMPORTED)
#set_target_properties(fmtc-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_FMTC})

#add_library(fmt-lib INTERFACE)
#add_dependencies(fmt-lib fmtc-lib ${U3_3RDLIB_NAME_FMT_UTIL})

#set(U3_DEPENDENCY_TARGETS_LIST ${U3_DEPENDENCY_TARGETS_LIST} ${U3_3RDLIB_NAME_FMT_UTIL})

#include_directories(${U3_INCLUDE_DIR_EXTLIB_FMT})
#ink_libraries(fmt-lib fmtc-lib)
