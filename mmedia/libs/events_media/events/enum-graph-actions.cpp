/**
\file       enum-graph-actions.cpp
\date       22.02.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-events-media-includes-int.hpp"
#include "base-data-event.hpp"
#include "enum-graph-actions.hpp"

namespace libs::events_media::events
{
auto
to_string (const GraphActions& val) -> const std::string&
{
  static const boost::unordered_flat_map< GraphActions, const std::string > vals = {
    { GraphActions::add, "add" },
    { GraphActions::disable, "disable" },
    { GraphActions::enable, "enable" },
    { GraphActions::get, "get" },
    { GraphActions::remove, "remove" },
    { GraphActions::unknown, "unknown" }
  };

  auto finger = vals.find (val);
  if (vals.end () == finger)
  {
    finger = vals.find (GraphActions::unknown);
  }
  return finger->second;
}
}   // namespace libs::events_media::events
