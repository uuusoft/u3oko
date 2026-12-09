#!/bin/bash
# precheck-code.sh
# author      Erashov Anton erashov2026@proton.me
# date        03.12.2026
# copyright   Erashov A.I.

clear

cd "$(dirname "${BASH_SOURCE[0]}")" || exit 1

python3 ./u3-applay-cmake-format.py
python3 ./u3-applay-clang-format-cpp.py
python3 ./u3-applay-clang-tidy.sh
