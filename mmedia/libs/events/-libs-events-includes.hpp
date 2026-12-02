#pragma once
/**
file        -libs-events-includes.hpp
\author     Erashov Anton erashov2026@proton.me
\date       10.12.2016
\brief      Файл, определяет набор интерфейсов и типов для ядра.
*/
#include "enum-deeps.hpp"
#include "enum-property-usings.hpp"
#include "ievent.hpp"

#include "wrapers/iwrap-base-event.hpp"
#include "wrapers/isync-event.hpp"
#include "wrapers/irequest-event.hpp"
#include "wrapers/ianswer-event.hpp"
#include "wrapers/iseq-event.hpp"

#include "props/details/rect.hpp"

#include "buf/-events-buf-const-vals.hpp"
#include "buf/event-bufs.hpp"

#include "io/ievents.hpp"

// EAI-REFACT remove exception include cast-events-funcs.hpp
#include "mmedia/libs/iproperties/helpers/cast-events-funcs.hpp"

#include "helpers/get-base-msg-funcs.hpp"
#include "helpers/wrap-events-funcs.hpp"

#include "events-register_events_in_archives.hpp"
