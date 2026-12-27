/**
\file       dbufs-str2eof-helper-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       09.03.2022
*/
#include "../../../-dbufs-includes-int.hpp"
#include "dbufs-str2eof-helper-funcs.hpp"

namespace services::dbufs::video::consts::offs
{
auto
str2eoffbuf (const std::string& key) -> const off_buf_type
{
  static const boost::unordered_flat_map< std::string, const off_buf_type, syn::UnifiedStringHash, std::equal_to<> > vals {
    { "", invalid },
    { "-", invalid },
    { "?", invalid },
    { "??", invalid },
    { "???", invalid },
    { std::string (invalid), invalid }
  };

  auto fngr = vals.find (key);
  if (vals.end () == fngr)
  {
    fngr = vals.find (std::string (invalid));
  }
  return fngr->second;
}
}   // namespace services::dbufs::video::consts::offs
