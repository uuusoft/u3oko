# author      Erashov Anton erashov2026@proton.me
# date        12.09.2024
# copyright   Erashov A.I.
# file        u3-dump-vars-func.cmake

macro(u3_dump_var val)
  message(NOTICE "*** ${val}=${${val}}")
endmacro(u3_dump_var)


function(u3_dump_vars)

  cmake_parse_arguments(
      U3_GVXX
      ""
      "STATUS_INFO;DEBUG_STOP"
      ""
      ${ARGN}
  )

  #message(NOTICE "****** BEGIN DUMP ${U3_GVXX_STATUS_INFO}")

  u3_dump_var(CMAKE_VERSION)
  u3_dump_var(CMAKE_SYSTEM_VERSION)
  u3_dump_var(U3_SANITY_TYPE)
  u3_dump_var(U3_3RDLIBS_URL_SRC)
  u3_dump_var(U3_3RDLIBS_URL_BIN)
  u3_dump_var(U3_FORCE_RECOMPILE_3RDLIBS)
  u3_dump_var(U3_FORCE_USE_EXTURL_3RDLIBS)
  #u3_dump_var(U3_DBG_EXTLIB_SKIP_SQLITE)
  u3_dump_var(U3_TARGET_PROPERTY_MSVC_RUNTIME_LIBRARY)
  u3_dump_var(U3_BUILD_AS_MONOLITH)
  u3_dump_var(CMAKE_MESSAGE_LOG_LEVEL)
  u3_dump_var(U3_ENV_PTR_BITS_COUNT)
  u3_dump_var(U3_PLATFORM_NAME)
  u3_dump_var(CMAKE_SYSTEM_NAME)
  u3_dump_var(CMAKE_GENERATOR_PLATFORM)
  u3_dump_var(CMAKE_SYSTEM_PROCESSOR)
  u3_dump_var(CMAKE_MAKE_PROGRAM)
  u3_dump_var(CMAKE_BUILD_TYPE)
  u3_dump_var(CMAKE_C_COMPILER)
  u3_dump_var(CMAKE_CXX_COMPILER)
  u3_dump_var(CMAKE_ASM_COMPILER)
  u3_dump_var(CMAKE_TOOLCHAIN_FILE)
  u3_dump_var(U3_PATH_ROOT)
  u3_dump_var(U3_SELECTED_LIBS_VARIABLE_LIST)
  u3_dump_var(U3_SELECTED_LIBS_LIST)
  u3_dump_var(U3_SELECTED_3RDLIBS_LIST)
  u3_dump_var(U3_LIBS_SYSTEM_STATIC_LIST)
  u3_dump_var(U3_DEPENDENCY_TARGETS_LIST)
  u3_dump_var(U3_SHARED_COMPILE_DEF_CPP)
  u3_dump_var(U3_SHARED_LINK_OPTIONS_CPP)
  u3_dump_var(U3_APPLS_LINK_OPTIONS_CPP)
  u3_dump_var(U3_DLLS_LINK_OPTIONS_CPP)
  u3_dump_var(CMAKE_C_FLAGS)
  u3_dump_var(CMAKE_CXX_FLAGS)
  u3_dump_var(CMAKE_CXX_FLAGS_DEBUG)
  u3_dump_var(CMAKE_CXX_FLAGS_RELEASE)
  u3_dump_var(CMAKE_EXE_LINKER_FLAGS)

  if (U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_ANDROID)
    u3_dump_var(ANDROID_NDK)
    u3_dump_var(ANDROID_ABI)
    u3_dump_var(ANDROID_ARM_MODE)
    u3_dump_var(ANDROID_PLATFORM)
    u3_dump_var(ANDROID_TOOLCHAIN)
    u3_dump_var(ANDROID_STL)
    #u3_dump_var(ANDROID_CPP_FEATURES)
  endif ()

  #message(NOTICE "****** END DUMP ${U3_GVXX_STATUS_INFO}")
  #if (U3_GVXX_DEBUG_STOP)
  #  message(FATAL_ERROR "${U3_MARK_DEBUG}stop")
  #endif ()
endfunction(u3_dump_vars)
