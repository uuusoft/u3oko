#!/bin/bash
# test-dbg-dll-address-clang-ninja.sh
# author      Erashov Anton erashov2026@proton.me
# date        03.12.2026
# copyright   Erashov A.I.

export U3_APPL_NAME=u3oko
export U3_COMMERCIAL_PART=0
export U3_AS_LIBS=0
export U3_TOOLCHAIN=./../cmake/toolchains/linux-x64-clang.cmake
export U3_SANITY=address
export U3_BUILD=Debug
export U3_BUILD_PREFIX=dbg
export U3_OS=Linux
export U3_GENERATOR=Ninja
export U3_USE_GIT_HASH_FOR_MARK_BUILD=TRUE

cd "$(dirname "${BASH_SOURCE[0]}")" || exit 1
source ./../../u3-build.sh
