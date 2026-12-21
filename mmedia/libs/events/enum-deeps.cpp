/**
\file       deeps-enum.cpp
\date       18.04.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "-libs-events-includes-int.hpp"
#include "enum-deeps.hpp"

namespace libs::events
{
auto
to_string (const Deeps& val) -> const std::string&
{
  static const boost::unordered_flat_map< Deeps, const std::string > vals {
    { Deeps::empty, "empty" },
    { Deeps::full, "full" },
    { Deeps::unknown, "unknown" }
  };

  auto finger { vals.find (val) };
  if (vals.end () == finger)
  {
    U3_XLOG_WARN ("unknown Deeps:{}", std::to_underlying (val));
    finger = vals.find (Deeps::unknown);
  }
  return finger->second;
}
}   // namespace libs::events
