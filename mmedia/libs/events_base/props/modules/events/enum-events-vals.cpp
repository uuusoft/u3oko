/**
\file       enum-events-vals.cpp
\date       14.09.2018
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../../-events-base-includes-int.hpp"
#include "enum-events-vals.hpp"

namespace libs::events_base::props::modules::events
{
auto
val2str (const EventsVals& val) -> const std::string&
{
  static boost::unordered_flat_map< EventsVals, const std::string > vals {
    { EventsVals::max_count_events, std::string (consts::max_count_events) },
    { EventsVals::max_size_database, std::string (consts::max_size_database) },
    { EventsVals::unknown, "unknown" },
  };

  auto finger = vals.find (val);
  if (finger == vals.end ())
  {
    U3_XLOG_WARN ("EventsVals to string:{}", std::to_underlying (val));
    finger = vals.find (EventsVals::unknown);
  }
  return finger->second;
}

auto
str2val (const std::string& str) -> EventsVals
{
  static const boost::unordered_flat_map< std::string, EventsVals, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> > str2val = {
    { std::string (consts::max_count_events), EventsVals::max_count_events },
    { std::string (consts::max_size_database), EventsVals::max_size_database }
  };

  auto find = str2val.find (str);
  if (str2val.end () == find)
  {
    U3_XLOG_WARN ("string to EventsVals:{}", str);
    return EventsVals::no_val;
  }
  return find->second;
}
}   // namespace libs::events_base::props::modules::events
