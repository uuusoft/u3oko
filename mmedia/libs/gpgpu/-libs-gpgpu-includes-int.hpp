#pragma once
/**
\file       -libs-gpgpu-includes-int.hpp
\date       20.12.2026
\author     Erashov Anton erashov2026@proton.me
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"

#include "mmedia/libs/ilink/-libs-ilink-const-vals.hpp"
#include "mmedia/libs/events/-libs-events-includes.hpp"
#include "mmedia/libs/link/-libs-link-includes.hpp"
#include "mmedia/libs/core/-libs-cores-core-includes.hpp"
#include "mmedia/libs/properties/-libs-properties-includes.hpp"

#include "mmedia/libs/events_base/-events-base-includes.hpp"
#include "mmedia/libs/events_log/-libs-events-log-includes.hpp"
// #include "mmedia/libs/events_media/-events-media-includes.hpp"
// #include "mmedia/libs/events_http/-events-http-includes.hpp"
// #include "mmedia/libs/events_msg/-events-msg-includes.hpp"
// #include "mmedia/libs/events_storage/-events-storage-includes.hpp"
// #include "mmedia/libs/events_user/-events-user-includes.hpp"

#include "mmedia/libs/optims/optim/io/-libs-optims-optim-io-includes.hpp"
#include "mmedia/libs/optims/optim/mcalls/-libs-optims-optim-mcalls-includes.hpp"

#include "mmedia/libs/iproperties/-libs-iproperties-includes.hpp"

#include "mmedia/modules/mlog/-module-log-includes.hpp"

#include "mmedia/services/doptim/-doptim-includes.hpp"

#include "slang/slang-skip.hpp"

#include "glsl/glsl-skip.hpp"
#include "glsl/glsl-add-const.hpp"
#include "glsl/glsl-graduent1.hpp"

#include "-libs-gpgpu-includes.hpp"

#undef U3_FILE_LOG_TAG
#define U3_FILE_LOG_TAG "u3libgpgpu         "


#if 0
#  include "mmedia/includes/includes-control-defines.hpp"
#  include "mmedia/includes/includes.hpp"

#  include "mmedia/libs/ilink/-libs-ilink-const-vals.hpp"
#  include "mmedia/libs/events/-libs-events-includes.hpp"
#  include "mmedia/libs/link/-libs-link-includes.hpp"
#  include "mmedia/libs/core/-libs-cores-core-includes.hpp"
#  include "mmedia/libs/properties/-libs-properties-includes.hpp"

#  include "mmedia/libs/optims/optim/io/-libs-optims-optim-io-includes.hpp"
#  include "mmedia/libs/optims/optim/mcalls/-libs-optims-optim-mcalls-includes.hpp"

#  include "mmedia/libs/events_base/-events-base-includes.hpp"
#  include "mmedia/libs/events_log/-libs-events-log-includes.hpp"
#  include "mmedia/libs/iproperties/-libs-iproperties-includes.hpp"
#  include "mmedia/libs/events_media/-events-media-includes.hpp"
#  include "mmedia/libs/events_http/-events-http-includes.hpp"
#  include "mmedia/libs/events_msg/-events-msg-includes.hpp"
#  include "mmedia/libs/events_storage/-events-storage-includes.hpp"
#  include "mmedia/libs/events_user/-events-user-includes.hpp"

#  include "mmedia/libs/icore/impl/base/-libs-icore-impl-base-includes.hpp"
#  include "mmedia/libs/icore/-libs-icore-includes.hpp"

#  include "mmedia/libs/gpgpu/-libs-gpgpu-includes.hpp"

#  include "mmedia/libs/optims/-libs-optims-includes.hpp"

#  include "mmedia/libs/proxy/-lib-proxy-includes.hpp"

#  include "mmedia/modules/mlog/-module-log-includes.hpp"

#endif