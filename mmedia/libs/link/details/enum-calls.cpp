/**
\file       enum-calls.cpp
\date       04.03.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-libs-link-includes-int.hpp"
#include "enum-calls.hpp"

namespace libs::link::details
{
auto
to_string (const Calls& val) -> const std::string&
{
  static const boost::unordered_flat_map< Calls, const std::string > vals {
    { Calls::set, "set" },
    { Calls::request, "request" },
    { Calls::answer, "answer" },
    { Calls::generate, "generate" },
    { Calls::unknown, "unknown" }
  };

  auto fngr { vals.find (val) };
  if (vals.end () == fngr)
  {
    fngr = vals.find (Calls::unknown);
  }
  return fngr->second;
}


auto
to_request (const std::string& val) -> Calls
{
  static const boost::unordered_flat_map< std::string, const Calls, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> > vals {
    { "set", Calls::set },
    { "request", Calls::request },
    { "answer", Calls::answer },
    { "generate", Calls::generate },
    { "unknown", Calls::unknown }
  };

  auto fngr { vals.find (val) };
  if (vals.end () == fngr)
  {
    U3_XLOG_WARN ("unknown Calls:{}", val);
    return Calls::request;
  }
  return fngr->second;
}
}   // namespace libs::link::details
