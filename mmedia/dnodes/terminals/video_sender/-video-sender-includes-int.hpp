#pragma once
/**
\file       -video-sender-includes-int.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../-dnodes-includes-int.hpp"
#include "mmedia/libs/events_gui/includes.hpp"
#include "mmedia/libs/events_storage/-events-storage-includes.hpp"
#include "mmedia/libs/events_http/-events-http-includes.hpp"
#include "mmedia/modules/mgui/io/includes.hpp"
#include "mmedia/modules/mlog/-module-log-includes.hpp"
#include "mmedia/libs/ilink/-libs-ilink-includes.hpp"

#include "-video-sender-syn.hpp"
#include "-video-sender-const-vals.hpp"
#include "video-sender-info-filter.hpp"
#include "iimpl-sender.hpp"
#include "impl2http/impl2http.hpp"
#include "impl2storage/-impl2storage-syn.hpp"
#include "impl2storage/impl2storage.hpp"
#include "impl2gui/impl2gui.hpp"

#undef U3_FILE_LOG_TAG
#define U3_FILE_LOG_TAG "u3videosender          "
