
#!/bin/bash
# rel-dll-address-clang-ninja.sh
# author      Erashov Anton erashov2026@proton.me
# date        01.01.2026
# copyright   Erashov A.I.

export U3_APPL_NAME=u3oko
export U3_COMMERCIAL_PART=1
export U3_AS_LIBS=0
export U3_TOOLCHAIN=./../cmake/toolchains/orangepi-arm64-clang.cmake
export U3_SANITY=address
export U3_BUILD=Release
export U3_BUILD_PREFIX=rel
export U3_OS=OrangePi
export U3_GENERATOR=Ninja

cd "$(dirname "${BASH_SOURCE[0]}")" || exit 1
source ./../../u3-build.sh
