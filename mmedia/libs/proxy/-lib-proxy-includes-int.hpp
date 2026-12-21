#pragma once
/**
\file       -lib-proxy-includes-int.hpp
\date       15.04.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"

#include "sys/enum-hardwares.hpp"
#include "sys/isys-info.hpp"

#include "sys/os/win32/sys-info-impl.hpp"
#include "sys/os/android/sys-info-impl.hpp"
#include "sys/os/lnux/sys-info-impl.hpp"
#include "sys/os/mac/sys-info-impl.hpp"

#include "dlls/freezer-dlls.hpp"

#include "../iproperties/appl_paths/-libs-iproperties-appl-paths-includes.hpp"

#undef U3_FILE_LOG_TAG
#define U3_FILE_LOG_TAG "u3libproxy         "
