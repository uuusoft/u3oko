#pragma once
/**
\file       -detect-face-includes-int.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"

#include "../../-dnodes-includes-int.hpp"

#ifndef U3_EXTLIB_DLIB_FORCE_SKIP_USE
#  include "dlib/image_processing/frontal_face_detector.h"
#  include "dlib/image_io.h"
#endif

#include "turbojpeg.h"   // debug
#include "mmedia/services/dbufs/-dbufs-includes.hpp"
#include "-detect-face-syn.hpp"

#ifndef U3_EXTLIB_DLIB_FORCE_SKIP_USE
#  include "helpers/copy2dlib-helper-func.hpp"
#endif

#undef U3_FILE_LOG_TAG
#define U3_FILE_LOG_TAG "u3detectface          "
