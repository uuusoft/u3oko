# author      Erashov Anton erashov2026@proton.me
# date        21.12.2026
# copyright   Erashov A.I.
# file        -services-dgpgpu.cmake

u3_add_target_dylib(
    TARGET_NAME dgpgpu-dll
    SOURCE_PATH ${U3_PATH_ROOT}/services/dgpgpu
    OUTPUT_NAME vdd_dgpgpu
    FORCE_TO_DYLIB FALSE
    USE_EXACTLY_SOURCE_FILES FALSE
    SOURCE_FILES ""
    EXTENDED_LIBS
    dbufs-dll
    DEPEND_TARGETS
    dbufs-dll
)
