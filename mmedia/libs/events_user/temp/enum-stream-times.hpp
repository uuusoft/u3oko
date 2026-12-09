#if 0
#  pragma once
/**
\file       enum-stream-times.hpp
\author     Erashov Anton erashov2026@proton.me
\date       12.08.2018
*/

namespace libs::events_storage
{
enum class StreamTimes : std::uint32_t
{
  exactly  = 0x00,   //<
  oldest   = 0x01,   //<
  youngest = 0x02,   //<
  unknown  = 0xFF    //<
};

auto to_string (const StreamTimes& )-> std::string;
auto        tag_invoke (::boost::json::value_from_tag, ::boost::json::value& , const StreamTimes& )-> void;
StreamTimes tag_invoke (::boost::json::value_to_tag< StreamTimes >, const ::boost::json::value& );
}   // namespace libs::events_storage
#endif
