/**
\file       enum-log-vals.cpp
\date       01.03.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../../-events-base-includes-int.hpp"
#include "property-log-module-event.hpp"

namespace libs::events_base::props::modules::log
{
// std::atomic< LogLevels > g_log_level = LogLevels::info;

auto
val2str (const LogVals& val) -> const std::string&
{
  static const boost::unordered_flat_map< LogVals, const std::string > vals = {
    { LogVals::max_cache_events, std::string (consts::max_cache_events) },
    { LogVals::ms_max_period_flush_events, std::string (consts::ms_max_period_flush_events) },
    { LogVals::max_size_one_log_file_byte, std::string (consts::max_size_one_log_file_byte) },
    { LogVals::enable_store_call_place, std::string (consts::enable_store_call_place) },
    { LogVals::enable_log_events, std::string (consts::enable_log_events) },
    { LogVals::log_level, std::string (consts::log_level) },
    { LogVals::enable_suppress_duplicate_msg, std::string (consts::enable_suppress_duplicate_msg) },
    { LogVals::no_val, std::string (consts::no_val) }
  };

  auto finger = vals.find (val);
  if (vals.end () == finger)
  {
    U3_XLOG_WARN ("LogVals to string:{}", std::to_underlying (val));
    finger = vals.find (LogVals::no_val);
  }
  return finger->second;
}


auto
str2val (const std::string& str) -> LogVals
{
  static const boost::unordered_flat_map< std::string, const LogVals, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> > str2val = {
    { std::string (consts::max_cache_events), LogVals::max_cache_events },
    { std::string (consts::ms_max_period_flush_events), LogVals::ms_max_period_flush_events },
    { std::string (consts::max_size_one_log_file_byte), LogVals::max_size_one_log_file_byte },
    { std::string (consts::enable_store_call_place), LogVals::enable_store_call_place },
    { std::string (consts::enable_log_events), LogVals::enable_log_events },
    { std::string (consts::log_level), LogVals::log_level },
    { std::string (consts::enable_suppress_duplicate_msg), LogVals::enable_suppress_duplicate_msg }
  };

  auto find = str2val.find (str);
  if (str2val.end () == find)
  {
    U3_XLOG_WARN ("string to LogVals:{}", str);
    return LogVals::no_val;
  }
  return find->second;
}
}   // namespace libs::events_base::props::modules::log
