# author      Erashov Anton erashov2026@proton.me
# date        19.12.2026
# copyright   Erashov A.I.
# file        u3-vulkan-hpp-lib-values.cmake

set(U3_3RDLIB_OSRC_URL_VULKAN_HPP https://github.com/KhronosGroup/Vulkan-Headers.git)
set(U3_3RDLIB_NAME_VULKAN_HPP vulkan-hpp)
#set(U3_3RDLIB_VER_VULKAN_HPP 1.4.335)
set(U3_3RDLIB_VER_VULKAN_HPP 1.3.231)
set(U3_3RDLIB_VER_VULKAN_HPP_CID 0)

# EAI-REFACT Текущая версия в NDK 30.0.14904198 - 317, надо бы автоматически вытягивать версию из core.hpp, но пока просто проверяем
#string(FIND "${ANDROID_NDK}" "30.0.14904198" U3_ANDROID_NDK_FOUND_INDEX)
# EAI-REFACT Текущая версия в 30.0.16248370 - 1.4.335, надо бы автоматически вытягивать версию из core.hpp, но пока просто проверяем
string(FIND "${ANDROID_NDK}" "30.0.16248370" U3_ANDROID_NDK_FOUND_INDEX)
if (U3_ANDROID_NDK_FOUND_INDEX EQUAL -1)
  message(FATAL_ERROR "вероятно нужно поправить версию U3_3RDLIB_VER_VULKAN_HPP=${U3_3RDLIB_VER_VULKAN_HPP} для ANDROID_NDK=${ANDROID_NDK}")
endif ()

set(U3_3RDLIB_NAME_VULKAN_HPP_BIN lib-vulkan-hpp-bin-${U3_3RDLIB_VER_VULKAN_HPP}-${U3_GENV_RAW_3RDLIB_POSTFIX}.zip)
set(U3_3RDLIB_ESRC_URL_VULKAN_HPP_BIN ${U3_3RDLIBS_URL_BIN}/${U3_3RDLIB_NAME_VULKAN_HPP_BIN})
set(U3_3RDLIB_ESRC_URL_VULKAN_HPP_SRC ${U3_3RDLIBS_URL_SRC}/lib-vulkan-hpp-src.zip)
set(U3_3RDLIB_VULKAN_HPP_FILE_NAME "${U3_PREFIX_LIB_NAME}vulkan-hpp-util.${U3_SUFFIX_LIB_NAME}")

set(U3_3RDLIB_VULKAN_HPP_0_MD5 222ebbe032f8c818386d3f66cc03ee84)
set(U3_3RDLIB_VULKAN_HPP_0_EXT_MD5 0)
set(U3_3RDLIB_VULKAN_HPP_EXT_MD5 0)

set(U3_3RDLIB_VULKAN_HPP_MD5 ${U3_3RDLIB_VULKAN_HPP_${U3_3RDLIB_VER_VULKAN_HPP_CID}_MD5})
