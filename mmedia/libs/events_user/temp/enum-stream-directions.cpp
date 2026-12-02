#if 0
/**
\file       enum-stream-directions.cpp
\author     Erashov Anton erashov2026@proton.me
\date       24.06.2022
*/
#  include "mmedia/includes/includes-control-defines.hpp"
#  include "mmedia/includes/includes.hpp"
#  include "-events-storage-includes-int.hpp"
#  include "enum-stream-directions.hpp"

namespace libs::events_storage
{
// EAI-REFACT
std::string
to_string (const StreamDirections& val)
{
  switch (val)
  {
  case StreamDirections::unknown:
    return "unknown";
  case StreamDirections::backward:
    return "backward";
  case StreamDirections::forward:
    return "forward";
  default:
    U3_XLOG_ERROR ("unknown StreamDirections:{}", U3_CAST_UINT32_FORCE (val));
    return "unknown StreamDirections";
  }
}
}   // namespace libs::events_storage
#endif
