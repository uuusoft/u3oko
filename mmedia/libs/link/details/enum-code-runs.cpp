/**
\file       enum-code-runs.hppcpp
\author     Erashov Anton erashov2026@proton.me
\date       04.03.2022
*/
#include "../-libs-link-includes-int.hpp"
#include "enum-code-runs.hpp"

namespace libs::link::details
{
auto
to_string (const CodeRuns& val) -> const std::string&
{
  static const boost::unordered_flat_map< CodeRuns, const std::string > vals {
    { CodeRuns::usual, "usual" },
    { CodeRuns::dll, "dll" },
    { CodeRuns::appl, "appl" },
    { CodeRuns::unknown, "unknown" }
  };

  auto fngr { vals.find (val) };
  if (vals.end () == fngr)
  {
    fngr = vals.find (CodeRuns::unknown);
  }
  return fngr->second;
}
}   // namespace libs::link::details
