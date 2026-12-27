# author      Erashov Anton erashov2026@proton.me
# date        18.12.2026
# copyright   Erashov A.I.
# file        u3-fmt-lib-values.cmake

set(U3_3RDLIB_OSRC_URL_FMT https://github.com/fmtlib/fmt.git)
set(U3_3RDLIB_NAME_FMT fmt)
# fmt version depends from kompute 11.0.0
set(U3_3RDLIB_VER_FMT 12.2.1)
#set(U3_3RDLIB_VER_FMT 11.1.0)
#set(U3_3RDLIB_VER_FMT 10.1.0)
set(U3_3RDLIB_VER_FMT_CID 0)

set(U3_3RDLIB_NAME_FMT_BIN lib-fmt-bin-${U3_3RDLIB_VER_FMT}-${U3_GENV_RAW_3RDLIB_POSTFIX}.zip)
set(U3_3RDLIB_ESRC_URL_FMT_BIN ${U3_3RDLIBS_URL_BIN}/${U3_3RDLIB_NAME_FMT_BIN})
set(U3_3RDLIB_ESRC_URL_FMT_SRC ${U3_3RDLIBS_URL_SRC}/lib-fmt-src.zip)
set(U3_3RDLIB_FMT_FILE_NAME "${U3_PREFIX_LIB_NAME}fmt.${U3_SUFFIX_LIB_NAME}")
set(U3_3RDLIB_FMTC_FILE_NAME "${U3_PREFIX_LIB_NAME}fmt-c.${U3_SUFFIX_LIB_NAME}")

set(U3_3RDLIB_FMT_0_MD5 b9937ee935c37730f9375967c6f4fbc8)
set(U3_3RDLIB_FMT_0_EXT_MD5 0)
set(U3_3RDLIB_FMT_EXT_MD5 0)

set(U3_3RDLIB_FMT_MD5 ${U3_3RDLIB_FMT_${U3_3RDLIB_VER_FMT_CID}_MD5})
