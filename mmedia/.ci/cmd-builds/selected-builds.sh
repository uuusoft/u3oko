#!/bin/bash
# selected-builds.sh
# author      Erashov Anton erashov2026@proton.me
# date        29.11.2026
# copyright   Erashov A.I.

appls=("u3oko")
platforms=("linux")
builds=("dbg" "rel")
compaunds=("lib")
#compaunds=("dll" "lib")
#compilers=("gcc" "clang")
compilers=("clang")
sanitazers=("none" "address" "ub")
#sanitazers=("none" "address" "thread" "ub")

for appl in "${appls[@]}"; do
    for platform in "${platforms[@]}"; do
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

                        sourcefile=./$appl/$platform/$build-$compaund-$sanitazer-$compiler-ninja.sh

                        if [[ ! -f "$sourcefile" ]]; then
                            echo "warning: $sourcefile does not exist." >&2
                        else
                            source $sourcefile
                            #cd ./.ci/cmds/
                            #exit 0
                        fi

                    done
                done
            done
        done
    done
done
