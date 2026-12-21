/**
\file       enum-log-process-actions.cpp
\author     Erashov Anton erashov2026@proton.me
\date       14.06.2022
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-libs-events-log-includes-int.hpp"
#include "enum-log-process-actions.hpp"

namespace libs::events_log::events
{
// EAI-REFACT
auto
to_string (const LogProcessActions& val) -> std::string
{
  switch (val)
  {
  case LogProcessActions::get_raw_log:
    return "get raw log";
  case LogProcessActions::unknown:
    return "unknown";
  default:
    U3_XLOG_ERROR ("unknown LogProcessActions:{}", std::to_underlying (val));
    return "unknown LogProcessActions";
  }
}


auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value&    jvs,
  const LogProcessActions& src) -> void
{
  jvs = std::to_underlying (src);
}


auto
tag_invoke (
  ::boost::json::value_to_tag< LogProcessActions >,
  const ::boost::json::value& jvs) -> LogProcessActions
{
  return ::libs::utility::casts::static_cast_helper< LogProcessActions > (::libs::utility::json::get_uint32 (jvs));
}
}   // namespace libs::events_log::events
