# author      Erashov Anton erashov2026@proton.me
# date        12.09.2024
# copyright   Erashov A.I.
# file        u3-shared-3rd-libs-list.cmake
# Определяем какие библиотеки мы будем добавлять в сборку в зависимости от типа приложения и пр.

include("./.ci/cmake/3rdlibs/prebuild-lib-hash-vals.cmake")

include("./.ci/cmake/3rdlibs/sqlite/u3-sqlite-lib.cmake")
set(U3_NAME_SQLITE_LIB u3-sqlite-lib)
set(U3_NAME_SQLITE_UTIL sqlite-util)
include("./.ci/cmake/3rdlibs/sqlitecpp/u3-sqlitecpp-lib.cmake")

# shared external libs
include("./.ci/cmake/3rdlibs/boost/u3-boost-lib.cmake")
include("./.ci/cmake/3rdlibs/turbojpeg/u3-turbojpeg-lib.cmake")
include("./.ci/cmake/3rdlibs/pugixml/u3-pugixml-lib.cmake")
include("./.ci/cmake/3rdlibs/openssl/u3-openssl-lib.cmake")
# for vulkan-compute
include("./.ci/cmake/3rdlibs/fmt/u3-fmt-lib.cmake")

if (U3_BUILD_TESTING)
  include("./.ci/cmake/3rdlibs/googletest/u3-googletest-lib.cmake")
endif ()

if (U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_LINUX OR
    U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_RASPBERRY OR
    U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_ORANGE_PI)
  set(U3_USE_WAYLAND_SCREENCAPTURE_LIB TRUE)
else ()
  set(U3_USE_WAYLAND_SCREENCAPTURE_LIB FALSE)
endif ()

# EAI-REFACT
if (U3_ENABLED_VULKAN_SUPPORT)
  if (U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_ANDROID)
    include("./.ci/cmake/3rdlibs/vulkan-hpp/u3-vulkan-hpp-lib.cmake")
    #set(Vulkan_GLSLC_EXECUTABLE "${ANDROID_NDK}/shader-tools/linux-x86_64/glslc")
    #set(Vulkan_GLSLANG_VALIDATOR_EXECUTABLE "${ANDROID_NDK}/shader-tools/linux-x86_64/glslangValidator")
    #target_link_libraries(your_native_lib PRIVATE vulkan)
    #find_package(Vulkan REQUIRED)
  endif ()

  find_package(Vulkan REQUIRED)
  set(U3_SHARED_LINK_OPTIONS_CPP ${U3_SHARED_LINK_OPTIONS_CPP} Vulkan::Vulkan)

  #include("./.ci/cmake/3rdlibs/vulkan-spirv/u3-vulkan-spirv-lib.cmake")
  include("./.ci/cmake/3rdlibs/vulkan-glslang/u3-vulkan-glslang-lib.cmake")
  include("./.ci/cmake/3rdlibs/vulkan-shaderc/u3-vulkan-shaderc-lib.cmake")
  include("./.ci/cmake/3rdlibs/vulkan-kompute/u3-vulkan-kompute-lib.cmake")
endif ()

if (U3_DBG_COMPILE_AT_BEGIN_EXTLIBS)
  # debug - force first compile
  include("./.ci/cmake/3rdlibs/stb/u3-stb-lib.cmake")
  include("./.ci/cmake/3rdlibs/openh264/u3-openh264-lib.cmake")
  include("./.ci/cmake/3rdlibs/dlib/u3-dlib-lib.cmake")

  if (U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_LINUX OR
      U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_RASPBERRY OR
      U3_PLATFORM_NAME STREQUAL U3_PLATFORM_NAME_ORANGE_PI)
    include("./.ci/cmake/3rdlibs/libv4l2cpp/u3-libv4l2cpp-lib.cmake")

    if (U3_COMMERCIAL_PART EQUAL 1)
      #include("./.ci/cmake/3rdlibs/libva/u3-libva-lib.cmake")
      #include("./.ci/cmake/3rdlibs/libva-utils/u3-libva-utils-lib.cmake")
      if (U3_USE_WAYLAND_SCREENCAPTURE_LIB)
        include("./.ci/cmake/3rdlibs/libscreencapture-wayland/u3-libscreencapture-wayland-lib.cmake")
      endif ()
      #include("./.ci/cmake/3rdlibs/libdatachannel/u3-libdatachannel-lib.cmake")
      #include( "./.ci/cmake/3rdlibs/libcamera/u3-libcamera-lib.cmake" )
    endif ()
  endif ()
endif ()
