#pragma once
/**
\file       -utility-lib-includes.hpp
\date       10.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "-utility-lib-const-vals.hpp"

#include "casts/memory-casts-funcs.hpp"
#include "casts/numeric-casts-funcs.hpp"
#include "casts/saturation-casts-funcs.hpp"

#include "checks/check-state-funcs.hpp"
#include "checks/check-ptr-funcs.hpp"

#include "utils/cuuid.hpp"
#include "utils/check-bounds-funcs.hpp"
#include "utils/values-storage.hpp"
#include "utils/val-transform-block.hpp"
#include "utils/unified-string-hash.hpp"

#include "sys/enum-hardwares.hpp"
#include "sys/isys-info.hpp"
#include "sys/factory-sys-info.hpp"

#include "sys/cpu/enum-cpu-exts.hpp"
#include "sys/cpu/enum-cpu-minor-exts.hpp"
#include "sys/cpu/enum-dsp-exts.hpp"
#include "sys/cpu/enum-gpu-exts.hpp"
#include "sys/cpu/support-extension-cpu.hpp"
#include "sys/cpu/text-ext-cpu.hpp"
#include "sys/cpu/text-minor-ext-cpu.hpp"
#include "sys/cpu/text-ext-dsp.hpp"
#include "sys/cpu/cpu-info.hpp"

#include "statistic/-expanded-times-syn.hpp"
#include "statistic/-expanded-times-const-vals.hpp"
#include "statistic/expanded-time.hpp"
#include "statistic/expanded-times.hpp"
// EAI-REFACT
// #include "statistic/helpers/expanded-times-helpers.hpp"

#include "mem/aligned-mem-funcs.hpp"
#include "mem/move-mem-ptr-funcs.hpp"
#include "mem/mem-copy-raw-func.hpp"
#include "mem/mem-copy-restride-func.hpp"
#include "mem/set-data-buf-funcs.hpp"
#include "mem/iblock-mem.hpp"

#include "dlls/dll-mock.hpp"
#include "dlls/freezer-dlls.hpp"
#include "dlls/decorate-dll-name-funcs.hpp"

#include "proxy/mem-proxy-base.hpp"

#include "process/process-helper-funcs.hpp"

#include "hboost/name-remover.hpp"

#include "thread/empty-mutex.hpp"
#include "thread/enum-priorities.hpp"

#include "fps/fps-controller.hpp"

#ifdef U3_OS_WIN32_DESKTOP
#  include "platforms/win32/last-error-funcs.hpp"
#  include "platforms/win32/process_gen_funcs.hpp"
#  include "platforms/win32/window_gen_funcs.hpp"
#  include "platforms/win32/safe_clear_funcs.hpp"
#  include "platforms/win32/guarde-gdi.hpp"
#  include "platforms/win32/handler-gdi-obj.hpp"
#endif

#include "uids/enum-id-val.hpp"

#include "uids/-fourcc-const-vals.hpp"
#include "uids/uids2bytes-funcs.hpp"

#include "sorting/includes.hpp"

#include "strings/codepage-convert-funcs.hpp"
#include "strings/work-with-string-bufs-funcs.hpp"

#include "files/libs-helpers-files-includes.hpp"

#include "base64/base64_encoding_funcs.hpp"

#include "time/time-point.hpp"
#include "time/timer.hpp"

#include "json/convert-json-helper-funcs.hpp"
#include "json/boost-serialization-json-funcs.hpp"

#include "log/log-source-place-func.hpp"
#include "log/suppressor-log-msgs.hpp"
#include "log/get-module-version-func.hpp"
#include "log/call-trace.hpp"

#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
// EAI-REFACT чтобы не тянуть зависимость от sqlite этот файл включается отдельно для каждого модуля, в котором есть потребность в sqlite.
#  include "sqlite/sql-resource-managment-helpers.hpp"
#  include "sqlite/sqlite-call-helper-funcs.hpp"
#endif
