/**
\file       enum-sync-times.cpp
\date       17.03.2026
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../-events-base-includes-int.hpp"
#include "enum-sync-times.hpp"

namespace libs::events_base::runtime::control
{
auto
to_string (const SyncTimes& val) -> std::string
{
  switch (val)
  {
  case SyncTimes::realtime:
    return "info";
  case SyncTimes::selected:
    return "selected";
  case SyncTimes::unknown:
    return "unknown";
  default:
    U3_XLOG_ERROR ("unknown SyncTimes:{}", std::to_underlying (val));
    return "unknown SyncTimes";
  }
}
}   // namespace libs::events_base::runtime::control
