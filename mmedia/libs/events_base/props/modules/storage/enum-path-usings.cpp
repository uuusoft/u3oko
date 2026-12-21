/**
\file       enum-path-usings.cpp
\date       18.05.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../../-events-base-includes-int.hpp"
#include "enum-path-usings.hpp"

namespace libs::events_base::props::modules::storage
{
auto
str2using_path (const std::string& str) -> PathUsings
{
  static const boost::unordered_flat_map< std::string, const PathUsings, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> > vals {
    { "", PathUsings::disabled },
    { "disabled", PathUsings::disabled },
    { "read_only", PathUsings::read_only },
    { "write_only", PathUsings::write_only },
    { "read_write", PathUsings::read_write }
  };

  auto find = vals.find (str);
  if (vals.end () == find)
  {
    U3_XLOG_WARN ("convert str2using_path:{}", str);
    return PathUsings::disabled;
  }
  return find->second;
}
}   // namespace libs::events_base::props::modules::storage
