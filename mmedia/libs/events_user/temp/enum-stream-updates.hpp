#if 0
#  pragma once
/**
\file       enum-stream-updates.hpp
\author     Erashov Anton erashov2026@proton.me
\date       24.07.2018
*/

namespace libs::events_storage
{
enum class StreamUpdates : std::uint32_t
{
  open               = 0x00,   //<
  close              = 0x01,   //<
  check_and_get_info = 0x02,   //<
  change             = 0x03,   //<
  unknown            = 0xFF    //<
};

auto to_string (const StreamUpdates& ) -> const std::string&;
auto                tag_invoke (::boost::json::value_from_tag, ::boost::json::value& jvs, const StreamUpdates& src) -> void;
StreamUpdates      tag_invoke (::boost::json::value_to_tag< StreamUpdates >, const ::boost::json::value& jvs);
}   // namespace libs::events_storage
#endif
