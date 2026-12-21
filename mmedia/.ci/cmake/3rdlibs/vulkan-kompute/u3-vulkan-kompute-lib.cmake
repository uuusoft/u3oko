# author      Erashov Anton erashov2026@proton.me
# date        18.12.2026
# copyright   Erashov A.I.
# file        u3-vulkan-kompute-lib.cmake

include("./.ci/cmake/3rdlibs/vulkan-kompute/u3-vulkan-kompute-lib-values.cmake")

set(U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL ${U3_3RDLIB_NAME_VULKAN_KOMPUTE}-util)

if (U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_ANDROID)
  set(U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL_EXT_CMAKE_FLAGS
      -DKOMPUTE_OPT_ANDROID_BUILD=ON
      -DKOMPUTE_OPT_DISABLE_VK_DEBUG_LAYERS=ON
      -DKOMPUTE_OPT_ENABLE_SPDLOG=OFF
      -DANDROID_PLATFORM=android-35
      -DANDROID_ABI=arm64-v8a
  )
  #-DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake \
  #message(FATAL_ERROR "U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL_EXT_CMAKE_FLAGS=${U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL_EXT_CMAKE_FLAGS}")
endif ()

u3_project_add(
    PROJECT_NAME ${U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL}
    #PROJECT_VERSION       "v${U3_3RDLIB_VER_VULKAN_KOMPUTE}"
    BIN_URL ${U3_3RDLIB_ESRC_URL_VULKAN_KOMPUTE_BIN}
    NAME_BIN_MD5 U3_3RDLIB_VULKAN_KOMPUTE${U3_3RDLIB_VER_VULKAN_KOMPUTE_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}
    BIN_MD5 ${U3_3RDLIB_VULKAN_KOMPUTE${U3_3RDLIB_VER_VULKAN_KOMPUTE_CID}_MD5_${U3_GENV_3RDLIB_POSTFIX}}
    SRC_URL ${U3_3RDLIB_OSRC_URL_VULKAN_KOMPUTE}
    SRC_MD5 ${U3_3RDLIB_VULKAN_KOMPUTE_MD5}
    ESRC_URL ${U3_3RDLIB_ESRC_URL_VULKAN_KOMPUTE_SRC}
    ESRC_MD5 ${U3_3RDLIB_VULKAN_KOMPUTE_EXT_MD5}
    PATCH_CMD "echo"
    INSTALL_COMMAND "echo"
    #INSTALL_COMMAND cmake --install build --prefix ./u3-install
    USE_HTTP_FOR_ESRC FALSE
    BUILD_IN_SOURCE FALSE
    IT_CMAKE_PROJECT TRUE
    FORCE_COMPILE FALSE
    EXT_CMAKE_ARGS
    -DKOMPUTE_OPT_DISABLE_VULKAN_VERSION_CHECK=ON
    -DKOMPUTE_OPT_INSTALL=OFF
    -DKOMPUTE_OPT_BUILD_TESTS=ON
    #-DKOMPUTE_OPT_ANDROID_BUILD=ON
    #-DKOMPUTE_OPT_DISABLE_VK_DEBUG_LAYERS=ON
    #-DKOMPUTE_OPT_ENABLE_SPDLOG=OFF
    #-DANDROID_PLATFORM=android-35
    #-DANDROID_ABI=arm64-v8a
    ${U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL_EXT_CMAKE_FLAGS}
)

ExternalProject_Get_Property(${U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL} install_dir)

set(U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE ${install_dir}/src/vulkan-kompute-util/src/include)

if (NOT U3_GVXX_SOURCE_TYPE STREQUAL "U3_ADD_PROJECT_RESULT_BIN")

  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE_FMT ${install_dir}/src/vulkan-kompute-util-build/_deps/fmt-src/include)
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE_GLSL ${install_dir}/src/vulkan-kompute-util-build/src/shaders/glsl)
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE ${install_dir}/src/vulkan-kompute-util-build/lib/${U3_3RDLIB_VULKAN_KOMPUTE_FILE_NAME})
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE_LOGGER ${install_dir}/src/vulkan-kompute-util-build/lib/${U3_3RDLIB_VULKAN_KOMPUTE_LOGGER_FILE_NAME})
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE_FMT ${install_dir}/src/vulkan-kompute-util-build/lib/${U3_3RDLIB_VULKAN_KOMPUTE_FMT_FILE_NAME})
  set(U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_KOMPUTE "${install_dir}/~temp-vulkan-kompute-util")

  add_custom_command(
      TARGET ${U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL}
      POST_BUILD
      COMMAND
      ${CMAKE_COMMAND} -E rm -Rf "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_KOMPUTE}"
      COMMAND
      ${CMAKE_COMMAND} -E make_directory "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_KOMPUTE}"
      COMMAND
      ${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/vulkan-kompute-util/src/include" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_KOMPUTE}/src/include"
      COMMAND
      ${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/vulkan-kompute-util-build/src/shaders" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_KOMPUTE}/src/shaders"
      COMMAND
      ${CMAKE_COMMAND} -E copy_directory_if_different "${U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE_FMT}" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_KOMPUTE}/src/include"
      COMMAND
      ${CMAKE_COMMAND} -E copy_directory_if_different "${install_dir}/src/vulkan-kompute-util-build/lib" "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_KOMPUTE}/lib"
      COMMAND
      ${CMAKE_COMMAND} -E chdir "${U3_BIN_TEMP_FOLDER_EXTLIB_VULKAN_KOMPUTE}" tar czvf "${install_dir}/../${U3_3RDLIB_NAME_VULKAN_KOMPUTE_BIN}" "./"
  )

else ()
  set(U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE_GLSL ${install_dir}/src/vulkan-kompute-util/src/shaders/glsl)
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE ${install_dir}/src/vulkan-kompute-util/lib/${U3_3RDLIB_VULKAN_KOMPUTE_FILE_NAME})
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE_LOGGER ${install_dir}/src/vulkan-kompute-util/lib/${U3_3RDLIB_VULKAN_KOMPUTE_LOGGER_FILE_NAME})
  set(U3_INSTALL_DIR_EXTLIB_VULKAN_FMT_LOGGER ${install_dir}/src/vulkan-kompute-util/lib/${U3_3RDLIB_VULKAN_KOMPUTE_FMT_FILE_NAME})
endif ()

#set(U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE "${U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE_UTIL}/lib/libkompute.a")
u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE} CONTENT "kompute")
u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE_LOGGER} CONTENT "kp_logger")
u3_make_fake_file(FILE_NAME ${U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE_FMT} CONTENT "kompute-fmt")
#message(FATAL_ERROR "U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE=${U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE}")

add_library(vulkan-kompute-lib STATIC IMPORTED)
set_target_properties(vulkan-kompute-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE})

add_library(vulkan-kompute-logger-lib STATIC IMPORTED)
set_target_properties(vulkan-kompute-logger-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE_LOGGER})

add_library(vulkan-kompute-fmt-lib STATIC IMPORTED)
set_target_properties(vulkan-kompute-fmt-lib PROPERTIES IMPORTED_LOCATION ${U3_INSTALL_DIR_EXTLIB_VULKAN_KOMPUTE_FMT})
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
    vulkan-kompute-lib
    vulkan-kompute-logger-lib
    vulkan-kompute-fmt-lib
    ${U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL}
    ${U3_3RDLIB_NAME_FMT_UTIL}
    ${U3_3RDLIB_NAME_VULKAN_HPP_UTIL}
)

set(U3_DEPENDENCY_TARGETS_LIST
    ${U3_DEPENDENCY_TARGETS_LIST}
    ${U3_3RDLIB_NAME_VULKAN_KOMPUTE_UTIL}
)

include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE})
include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE_GLSL})
include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE_FMT})
#include_directories(${U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE}/kompute/operations)
#message(FATAL_ERROR "${U3_INCLUDE_DIR_EXTLIB_VULKAN_KOMPUTE}/kompute/operations")

# Then add it to the library, so you can access it later in your code
#add_library(shader INTERFACE "shader/my_shader.hpp")
#target_include_directories(shader INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)

#target_link_libraries(kompute_array_mult PRIVATE shader kompute::kompute)
#link_libraries(kompute)
link_libraries(vulkan-kompute-lib vulkan-kompute-logger-lib vulkan-kompute-fmt-lib)
