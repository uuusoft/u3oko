/**
\file       enum-property-usings.cpp
\date       18.04.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "-libs-events-includes-int.hpp"
#include "enum-property-usings.hpp"

namespace libs::events
{
auto
to_string (const PropertyUsings& val) -> const std::string&
{
  static const boost::unordered_flat_map< PropertyUsings, const std::string > vals {
    { PropertyUsings::disabled, "disabled" },
    { PropertyUsings::enabled, "enabled" },
    { PropertyUsings::automatic, "automatic" },
    { PropertyUsings::unknown, "unknown" }
  };

  auto finger { vals.find (val) };
  if (vals.end () == finger)
  {
    U3_XLOG_WARN ("unknown PropertyUsings:{}", std::to_underlying (val));
    finger = vals.find (PropertyUsings::unknown);
  }
  return finger->second;
}
}   // namespace libs::events
