#pragma once
/**
\file       enum-events-vals.hpp
\date       14.09.2018
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::props::modules::events
{
enum class EventsVals : std::uint32_t
{
  max_count_events  = 0x00,   //<
  max_size_database = 0x01,   //<
  no_val            = 0x1E,   //<
  max_val           = 0x1F,   //<
  unknown           = 0xFF    //< Не определенно для общности
};

auto val2str (const EventsVals&) -> const std::string&;
auto str2val (const std::string&) -> EventsVals;
}   // namespace libs::events_base::props::modules::events
