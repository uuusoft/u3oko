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
  static const boost::unordered_flat_map< std::string, const off_buf_type, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> > vals {
    { "", invalid },
    { "-", invalid },
    { "?", invalid },
    { "??", invalid },
    { "???", invalid },
    { std::string (invalid), invalid }
  };

  auto finger = vals.find (key);
  if (vals.end () == finger)
  {
    finger = vals.find (std::string (invalid));
  }
  return finger->second;
}
}   // namespace services::dbufs::video::consts::offs
