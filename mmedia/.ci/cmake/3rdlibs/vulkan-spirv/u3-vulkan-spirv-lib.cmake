# author      Erashov Anton erashov2026@proton.me
# date        18.12.2026
# copyright   Erashov A.I.
# file        u3-vulkan-spirv-lib.cmake

include("./.ci/cmake/3rdlibs/vulkan-spirv/u3-vulkan-spirv-lib-values.cmake")

set(U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL ${U3_3RDLIB_NAME_VULKAN_SPIRV}-util)

if (U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_ANDROID)
  set(U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL_EXT_CMAKE_FLAGS
      #    -DSPIRV_OPT_ANDROID_BUILD=ON
      #    -DSPIRV_OPT_DISABLE_VK_DEBUG_LAYERS=ON
      #    -DSPIRV_OPT_ENABLE_SPDLOG=OFF
      #    -DANDROID_PLATFORM=android-35
      #    -DANDROID_ABI=arm64-v8a
  )
endif ()

u3_project_add(
    PROJECT_NAME ${U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL}
    PROJECT_VERSION "vulkan-sdk-${U3_3RDLIB_VER_VULKAN_SPIRV}"
    BIN_URL ${U3_3RDLIB_ESRC_URL_VULKAN_SPIRV_BIN}
    NAME_BIN_MD5 U3_3RDLIB_VULKAN_SPIRV${U3_3RDLIB_VER_VULKAN_SPIRV_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}
    BIN_MD5 ${U3_3RDLIB_VULKAN_SPIRV${U3_3RDLIB_VER_VULKAN_SPIRV_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}}
    SRC_URL ${U3_3RDLIB_OSRC_URL_VULKAN_SPIRV}
    SRC_MD5 ${U3_3RDLIB_VULKAN_SPIRV_MD5}
    ESRC_URL ${U3_3RDLIB_ESRC_URL_VULKAN_SPIRV_SRC}
    ESRC_MD5 ${U3_3RDLIB_VULKAN_SPIRV_EXT_MD5}
    #PATCH_CMD "echo"
    PATCH_CMD
    ${CMAKE_COMMAND} -E chdir <SOURCE_DIR> python3 utils/git-sync-deps
    INSTALL_COMMAND "echo"
    USE_HTTP_FOR_ESRC FALSE
    BUILD_IN_SOURCE FALSE
    IT_CMAKE_PROJECT TRUE
    FORCE_COMPILE FALSE
    EXT_CMAKE_ARGS
    #-DSPIRV_SKIP_TESTS=ON
    #-DSPIRV_SKIP_INSTALL=ON
    #-DSPIRV_ENABLE_TESTS=OFF
    #-DSPIRV_ENABLE_TESTS=OFF
    #-DSPIRV_SKIP_EXAMPLES=ON
    #-DSPIRV_SKIP_EXECUTABLES=ON
    #-DSPIRV_SKIP_COPYRIGHT_CHECK=ON
    #-DSPIRV_CROSS_EXCEPTIONS_TO_ASSERTIONS
    #-DDISABLE_EXCEPTIONS
    #-DSPIRV_THIRD_PARTY_ROOT_DIR
    #-DSPIRV_GOOGLE_TEST_DIR
    #-DSPIRV_SPIRV_TOOLS_DIR
    #-DSPIRV_SPIRV_HEADERS_DIR
    #-DSPIRV_GLSLANG_DIR=${U3_DIR_EXTLIB_VULKAN_GLSLANG}
    #-DSPIRV_EFFCEE_DIR
    #-DSPIRV_RE2_DIR
    #-DSPIRV_TINT_DIR
    #-DSPIRV_ABSL_DIR
    #-DENABLE_OPT=OFF
    #-DSPIRV_OPT_DISABLE_VULKAN_VERSION_CHECK=ON
    #-DSPIRV_OPT_INSTALL=OFF
    #-DSPIRV_OPT_BUILD_TESTS=ON
    #-DSPIRV_OPT_ANDROID_BUILD=ON
    #-DSPIRV_OPT_DISABLE_VK_DEBUG_LAYERS=ON
    #-DSPIRV_OPT_ENABLE_SPDLOG=OFF
    #-DANDROID_PLATFORM=android-35
    #-DANDROID_ABI=arm64-v8a
    ${U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL_EXT_CMAKE_FLAGS}
)

ExternalProject_Get_Property(${U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL} install_dir)

set(U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV ${install_dir}/src/vulkan-spirv-util/guslang/Include)
set(U3_DIR_EXTLIB_VULKAN_SPIRV ${install_dir}/src/vulkan-spirv-util)

if (NOT U3_GVXX_SOURCE_TYPE STREQUAL "U3_ADD_PROJECT_RESULT_BIN")

  #set(U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV_FMT ${install_dir}/src/vulkan-spirv-util-build/_deps/fmt-src/include)
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV ${install_dir}/src/vulkan-spirv-util/gislang/Include)
  #set(U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV_SPIRV ${install_dir}/src/vulkan-spirv-util/)
  #et(U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV_MI ${install_dir}/src/vulkan-spirv-util/guslang/MachineIndependent)
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV ${install_dir}/src/vulkan-spirv-util-build/spirv/${U3_3RDLIB_VULKAN_SPIRV_FILE_NAME})
  #set(U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV_LOGGER ${install_dir}/src/vulkan-spirv-util-build/lib/${U3_3RDLIB_VULKAN_SPIRV_LOGGER_FILE_NAME})
  #set(U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV_FMT ${install_dir}/src/vulkan-spirv-util-build/lib/${U3_3RDLIB_VULKAN_SPIRV_FMT_FILE_NAME})
  set(U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_SPIRV "${install_dir}/~temp-vulkan-spirv-util")

  add_custom_command(
      TARGET ${U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL}
      POST_BUILD
      COMMAND
      ${CMAKE_COMMAND} -E rm -Rf "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_SPIRV}"
      COMMAND
      ${CMAKE_COMMAND} -E make_directory "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_SPIRV}"
      #COMMAND
      #${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/vulkan-spirv-util/src/include" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_SPIRV}/src/include"
      #COMMAND
      #${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/vulkan-spirv-util-build/src/shaders" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_SPIRV}/src/shaders"
      #COMMAND
      #${CMAKE_COMMAND} -E copy_directory_if_different "${U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV_FMT}" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_SPIRV}/src/include"
      #COMMAND
      #${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/vulkan-spirv-util-build/lib" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_SPIRV}/lib"
      COMMAND
      ${CMAKE_COMMAND} -E chdir "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_SPIRV}" tar czvf "${install_dir}/../${U3_3RDLIB_NAME_VULKAN_SPIRV_BIN}" "./"
  )

else ()
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV ${install_dir}/src/vulkan-spirv-util/gislang/Include)
  #set(U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV_SPIRV ${install_dir}/src/vulkan-spirv-util/)
  #set(U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV_MI ${install_dir}/src/vulkan-spirv-util/guslang/MachineIndependent)
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV ${install_dir}/src/vulkan-spirv-util/spirv/${U3_3RDLIB_VULKAN_SPIRV_FILE_NAME})
  #set(U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV_LOGGER ${install_dir}/src/vulkan-spirv-util/lib/${U3_3RDLIB_VULKAN_SPIRV_LOGGER_FILE_NAME})
  #set(U3_INSTALL_DIR_EXTLIB_VULKAN_FMT_LOGGER ${install_dir}/src/vulkan-spirv-util/lib/${U3_3RDLIB_VULKAN_SPIRV_FMT_FILE_NAME})
endif ()

#set(U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV "${U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV_UTIL}/lib/libspirv.a")
u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV} CONTENT "spirv")
#u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV_LOGGER} CONTENT "kp_logger")
#u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV_FMT} CONTENT "spirv-fmt")
#message(FATAL_ERROR "U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV=${U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV}")

add_library(vulkan-spirv-lib STATIC IMPORTED)
set_target_properties(vulkan-spirv-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV})

#add_library(vulkan-spirv-logger-lib STATIC IMPORTED)
#set_target_properties(vulkan-spirv-logger-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV_LOGGER})

#add_library(vulkan-spirv-fmt-lib STATIC IMPORTED)
#set_target_properties(vulkan-spirv-fmt-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_VULKAN_SPIRV_FMT})
#    set(U3_INSTALL_DIR_EXTLIB_OPENSSL "${U3_INSTALL_DIR_EXTLIB_OPENSSL_UTIL}/lib/libssl.a")
#    set(U3_INSTALL_DIR_EXTLIB_CRYPTO "${U3_INSTALL_DIR_EXTLIB_OPENSSL_UTIL}/lib/libcrypto.a")
#  else ()
#    message(FATAL_ERROR "unsupported OS ${U3_PLATFORM_NAME}")
#  endif ()

#set(U3_INSTALL_DIR_EXTLIB_OPENSSL "${install_dir}/src/openssl-util-build/${U3_ADD2PATH_EXTLIB_OPENSSL}${U3_PREFIX_LIB_NAME}u3-openssl-lib.${U3_SUFFIX_LIB_NAME}")
#  set(U3_BIN_TEMP_FOLDER_EXTLIB_OPENSSL "${install_dir}/~temp-openssl-util")

#u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_OPENSSL} CONTENT "openssl")
#u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_CRYPTO} CONTENT "crypto")

#add_library(openssl-lib STATIC IMPORTED)
#add_dependencies(openssl-lib ${U3_3RDLIB_NAME_OPENSSL_UTIL})
#set_target_properties(openssl-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_OPENSSL})

add_dependencies(
    vulkan-spirv-lib
    #    vulkan-spirv-logger-lib
    #    vulkan-spirv-fmt-lib
    ${U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL}
    #${U3_3RDLIB_NAME_VULKAN_GLSLANG_UTIL}
    #${U3_3RDLIB_NAME_FMT_UTIL}
    #${U3_3RDLIB_NAME_VULKAN_HPP_UTIL}
)

set(U3_DEPENDENCY_TARGETS_LIST
    ${U3_DEPENDENCY_TARGETS_LIST}
    ${U3_3RDLIB_NAME_VULKAN_SPIRV_UTIL}
)

include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV})
#include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV_SPIRV})
#include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV_MI})
#include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV}/spirv/operations)
#message(FATAL_ERROR "${U3_INCLUDE_DIR_EXTLIB_VULKAN_SPIRV}/spirv/operations")

# Then add it to the library, so you can access it later in your code
#add_library(shader INTERFACE "shader/my_shader.hpp")
#target_include_directories(shader INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)

#target_link_libraries(spirv_array_mult PRIVATE shader spirv::spirv)
#link_libraries(spirv)
#link_libraries(vulkan-spirv-lib)
