/**
\file       enum-log-levels.cpp
\author     Erashov Anton erashov2026@proton.me
\date       02.03.2022
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "enum-log-levels.hpp"

namespace libs::events_base::props::modules::log
{
auto
from_raw_val (std::uint32_t val) -> LogLevels
{
  return ::libs::utility::casts::static_cast_helper< LogLevels > (val);
}

auto
to_string (const LogLevels& val) -> const std::string&
{
  static const boost::unordered_flat_map< LogLevels, const std::string > vals {
    { LogLevels::disable, "disable" },
    { LogLevels::debug, "debug" },
    { LogLevels::develop, "develop" },
    { LogLevels::exception, "exception" },
    { LogLevels::invalid_state, "invalid_state" },
    { LogLevels::error, "error" },
    { LogLevels::warning, "warning" },
    { LogLevels::mark, "mark" },
    { LogLevels::info, "info" },
    { LogLevels::timing, "timing" },
    { LogLevels::data, "data" },
    { LogLevels::unknown, "unknown" }
  };

  auto finger = vals.find (val);
  if (vals.end () == finger)
  {
    U3_XLOG_WARN ("Unknown LogLevels:{}", std::to_underlying (val));
    finger = vals.find (LogLevels::unknown);
  }
  return finger->second;
}
}   // namespace libs::events_base::props::modules::log
