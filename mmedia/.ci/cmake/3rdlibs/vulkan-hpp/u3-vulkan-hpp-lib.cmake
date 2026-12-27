# author      Erashov Anton erashov2026@proton.me
# date        21.03.2026
# copyright   Erashov A.I.
# file        u3-vulkan-hpp-lib.cmake

include("./.ci/cmake/3rdlibs/vulkan-hpp/u3-vulkan-hpp-lib-values.cmake")

set(U3_3RDLIB_NAME_VULKAN_HPP_UTIL ${U3_3RDLIB_NAME_VULKAN_HPP}-util)

u3_project_add(
    PROJECT_NAME ${U3_3RDLIB_NAME_VULKAN_HPP_UTIL}
    PROJECT_VERSION "v${U3_3RDLIB_VER_VULKAN_HPP}"
    BIN_URL ${U3_3RDLIB_ESRC_URL_VULKAN_HPP_BIN}
    NAME_BIN_MD5 U3_3RDLIB_VULKAN_HPP${U3_3RDLIB_VER_VULKAN_HPP_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}
    BIN_MD5 ${U3_3RDLIB_VULKAN_HPP${U3_3RDLIB_VER_VULKAN_HPP_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}}
    SRC_URL ${U3_3RDLIB_OSRC_URL_VULKAN_HPP}
    SRC_MD5 ${U3_3RDLIB_VULKAN_HPP_MD5}
    ESRC_URL ${U3_3RDLIB_ESRC_URL_VULKAN_HPP_SRC}
    ESRC_MD5 ${U3_3RDLIB_VULKAN_HPP_EXT_MD5}
    PATCH_CMD "echo"
    INSTALL_COMMAND "echo"
    USE_HTTP_FOR_ESRC FALSE
    BUILD_IN_SOURCE FALSE
    IT_CMAKE_PROJECT FALSE
    FORCE_COMPILE FALSE
    EXT_CMAKE_ARGS ""
)

ExternalProject_Get_Property(${U3_3RDLIB_NAME_VULKAN_HPP_UTIL} install_dir)

set(U3_INCLUDE_DIR_EXTLIB_VULKAN_HPP ${install_dir}/src/vulkan-hpp-util/include)

if (NOT U3_GVXX_SOURCE_TYPE STREQUAL "U3_ADD_PROJECT_RESULT_BIN")

  set(U3_INSTALL_DIR_EXTLIB_VULKAN_HPP ${install_dir}/src/vulkan-hpp-util-build/${U3_3RDLIB_VULKAN_HPP_FILE_NAME})
  set(U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_HPP "${install_dir}/~temp-vulkan-hpp-util")

  add_custom_command(
      TARGET ${U3_3RDLIB_NAME_VULKAN_HPP_UTIL}
      POST_BUILD
      COMMAND
      ${CMAKE_COMMAND} -E rm -Rf "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_HPP}"
      COMMAND
      ${CMAKE_COMMAND} -E make_directory "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_HPP}"
      COMMAND
      ${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/vulkan-hpp-util/include/" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_HPP}/include"
      COMMAND
      ${CMAKE_COMMAND} -E chdir "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_HPP}" tar czvf "${install_dir}/../${U3_3RDLIB_NAME_VULKAN_HPP_BIN}" "./"
  )

else ()
  # EAI-REFACT куда девается директория include при распаковке?
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_HPP ${install_dir}/src/vulkan-hpp-util)
endif ()

add_library(vulkan-hpp-lib INTERFACE)
add_dependencies(vulkan-hpp-lib ${U3_3RDLIB_NAME_VULKAN_HPP_UTIL})

set(U3_DEPENDENCY_TARGETS_LIST
    ${U3_DEPENDENCY_TARGETS_LIST}
    ${U3_3RDLIB_NAME_VULKAN_HPP_UTIL}
)

include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_HPP})
