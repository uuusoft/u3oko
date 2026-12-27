# author      Erashov Anton erashov2026@proton.me
# date        18.12.2026
# copyright   Erashov A.I.
# file        u3-vulkan-glslang-lib.cmake

include("./.ci/cmake/3rdlibs/vulkan-glslang/u3-vulkan-glslang-lib-values.cmake")

set(U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL ${U3_3RDLIB_NAME_VULKAN_GLSLANG}-util)

if (U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_ANDROID)
  #set(U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL_EXT_CMAKE_FLAGS
  #    -DGLSLANG_OPT_ANDROID_BUILD=ON
  #    -DGLSLANG_OPT_DISABLE_VK_DEBUG_LAYERS=ON
  #    -DGLSLANG_OPT_ENABLE_SPDLOG=OFF
  #    -DANDROID_PLATFORM=android-35
  #    -DANDROID_ABI=arm64-v8a
  #)
  #-DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake \
  #message(FATAL_ERROR "U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL_EXT_CMAKE_FLAGS=${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL_EXT_CMAKE_FLAGS}")
endif ()

u3_project_add(
    PROJECT_NAME ${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL}
    PROJECT_VERSION "${U3_3RDLIB_VER_VULKAN_GLSLANG}"
    BIN_URL ${U3_3RDLIB_ESRC_URL_VULKAN_GLSLANG_BIN}
    NAME_BIN_MD5 U3_3RDLIB_VULKAN_GLSLANG${U3_3RDLIB_VER_VULKAN_GLSLANG_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}
    BIN_MD5 ${U3_3RDLIB_VULKAN_GLSLANG${U3_3RDLIB_VER_VULKAN_GLSLANG_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}}
    SRC_URL ${U3_3RDLIB_OSRC_URL_VULKAN_GLSLANG}
    SRC_MD5 ${U3_3RDLIB_VULKAN_GLSLANG_MD5}
    ESRC_URL ${U3_3RDLIB_ESRC_URL_VULKAN_GLSLANG_SRC}
    ESRC_MD5 ${U3_3RDLIB_VULKAN_GLSLANG_EXT_MD5}
    PATCH_CMD "echo"
    INSTALL_COMMAND "echo"
    USE_HTTP_FOR_ESRC FALSE
    BUILD_IN_SOURCE FALSE
    IT_CMAKE_PROJECT TRUE
    FORCE_COMPILE FALSE
    EXT_CMAKE_ARGS
    -DENABLE_HLSL=OFF
    -DENABLE_GLSLANG_BINARIES=OFF
    -DBUILD_SHARED_LIBS=OFF
    -DGLSLANG_TESTS=OFF
    -DENABLE_SPIRV=OFF
    -DENABLE_OPT=OFF
    -DGLSLANG_TESTS_DEFAULT=OFF
    -DGLSLANG_ENABLE_INSTALL_DEFAULT=OFF
    -DGLSLANG_ENABLE_INSTALL=OFF
    -DGLSLANG_OPT_INSTALL=OFF
    -DSHADERC_SKIP_INSTALL=ON
    #-DGLSLANG_OPT_BUILD_TESTS=ON
    #-DGLSLANG_OPT_ANDROID_BUILD=ON
    #-DGLSLANG_OPT_DISABLE_VK_DEBUG_LAYERS=ON
    #-DGLSLANG_OPT_ENABLE_SPDLOG=OFF
    #-DANDROID_PLATFORM=android-35
    #-DANDROID_ABI=arm64-v8a
    #${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL_EXT_CMAKE_FLAGS}
)

ExternalProject_Get_Property(${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL} install_dir)

set(U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG ${install_dir}/src/vulkan-glslang-util/guslang/Include)
set(U3_DIR_EXTLIB_VULKAN_GLSLANG ${install_dir}/src/vulkan-glslang-util)

if (NOT U3_GVXX_SOURCE_TYPE STREQUAL "U3_ADD_PROJECT_RESULT_BIN")

  #set(U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_FMT ${install_dir}/src/vulkan-glslang-util-build/_deps/fmt-src/include)
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG ${install_dir}/src/vulkan-glslang-util/gislang/Include)
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_SPIRV ${install_dir}/src/vulkan-glslang-util/)
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_MI ${install_dir}/src/vulkan-glslang-util/guslang/MachineIndependent)
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_GLSLANG ${install_dir}/src/vulkan-glslang-util-build/glslang/${U3_3RDLIB_VULKAN_GLSLANG_FILE_NAME})
  #set(U3_INSTALL_DIR_EXTLIB_VULKAN_GLSLANG_LOGGER ${install_dir}/src/vulkan-glslang-util-build/lib/${U3_3RDLIB_VULKAN_GLSLANG_LOGGER_FILE_NAME})
  #set(U3_INSTALL_DIR_EXTLIB_VULKAN_GLSLANG_FMT ${install_dir}/src/vulkan-glslang-util-build/lib/${U3_3RDLIB_VULKAN_GLSLANG_FMT_FILE_NAME})
  set(U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_GLSLANG "${install_dir}/~temp-vulkan-glslang-util")

  add_custom_command(
      TARGET ${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL}
      POST_BUILD
      COMMAND
      ${CMAKE_COMMAND} -E rm -Rf "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_GLSLANG}"
      COMMAND
      ${CMAKE_COMMAND} -E make_directory "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_GLSLANG}/lib"
      COMMAND
      ${CMAKE_COMMAND} -E copy_directory_if_different "${U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_SPIRV}/glslang" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_GLSLANG}/glslang"
      COMMAND
      ${CMAKE_COMMAND} -E copy_directory_if_different "${U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_SPIRV}/SPIRV" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_GLSLANG}/SPIRV"
      COMMAND
      ${CMAKE_COMMAND} -E copy "${install_dir}/src/vulkan-glslang-util-build/glslang/*.a" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_GLSLANG}/lib"
      #COMMAND
      #${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/vulkan-glslang-util-build/glslang" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_GLSLANG}/lib"
      COMMAND
      ${CMAKE_COMMAND} -E chdir "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_GLSLANG}" tar czvf "${install_dir}/../${U3_3RDLIB_NAME_VULKAN_GLSLANG_BIN}" "./"
  )

else ()
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG ${install_dir}/src/vulkan-glslang-util/gislang/Include)
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_SPIRV ${install_dir}/src/vulkan-glslang-util/)
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_MI ${install_dir}/src/vulkan-glslang-util/guslang/MachineIndependent)
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_GLSLANG ${install_dir}/src/vulkan-glslang-util/glslang/${U3_3RDLIB_VULKAN_GLSLANG_FILE_NAME})
  #set(U3_INSTALL_DIR_EXTLIB_VULKAN_GLSLANG_LOGGER ${install_dir}/src/vulkan-glslang-util/lib/${U3_3RDLIB_VULKAN_GLSLANG_LOGGER_FILE_NAME})
  #set(U3_INSTALL_DIR_EXTLIB_VULKAN_FMT_LOGGER ${install_dir}/src/vulkan-glslang-util/lib/${U3_3RDLIB_VULKAN_GLSLANG_FMT_FILE_NAME})
endif ()

u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_VULKAN_GLSLANG} CONTENT "glslang")

add_library(vulkan-glslang-lib STATIC IMPORTED)
set_target_properties(vulkan-glslang-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_VULKAN_GLSLANG})

add_dependencies(
    ${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL}
    #${U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL}
)


add_dependencies(
    vulkan-glslang-lib
    #    vulkan-glslang-logger-lib
    #    vulkan-glslang-fmt-lib
    ${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL}
    #${U3_3RDLIB_NAME_FMT_UTIL}
    #${U3_3RDLIB_NAME_VULKAN_HPP_UTIL}
    #${U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL}
)

set(U3_DEPENDENCY_TARGETS_LIST
    ${U3_DEPENDENCY_TARGETS_LIST}
    ${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL}
)

include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG})
include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_SPIRV})
include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_GLSLANG_MI})
