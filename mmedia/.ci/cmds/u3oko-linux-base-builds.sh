#!/bin/bash
# u3oko-linux-base-builds.sh
# author      Erashov Anton erashov2026@proton.me
# date        29.11.2026
# copyright   Erashov A.I.

builds=("dbg" "rel")
compaunds=("dll" "lib")
compilers=("clang" "gcc")
sanitazers=("none" "address" "thread" "ub")
#source ./u3oko-linux-dbg-dll-none-clang-ninja.sh

for build in "${builds[@]}"; do
    for compaund in "${compaunds[@]}"; do
        for sanitazer in "${sanitazers[@]}"; do
            for compiler in "${compilers[@]}"; do
                unset U3_APPL_NAME
                unset U3_COMMERCIAL_PART
                unset U3_AS_LIBS
                unset U3_TOOLCHAIN
                unset U3_SANITY
                unset U3_BUILD
                unset U3_BUILD_PREFIX
                unset U3_OS
                unset U3_GENERATOR

                #FILE=""
                #if [[ ! -f "$FILE" ]]; then
                #    echo "Error: $FILE does not exist." >&2
                #    exit 1
                #fi

                source ./u3oko-linux-$build-$compaund-$sanitazer-$compiler-ninja.sh

                cd ./.ci/cmds/
            done
        done
    done
done
