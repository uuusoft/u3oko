#pragma once
/**
\file       enum-stream-actions.hpp
\author     Erashov Anton erashov2026@proton.me
\date       21.08.2018
*/

namespace libs::events_storage
{
enum class StreamActions : std::uint32_t
{
  read         = 0x00,   //<
  write        = 0x01,   //<
  modification = 0x02,   //<
  unknown      = 0xFF    //<
};

// EAI-REFACT
auto to_string (const StreamActions&) -> std::string;
auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const StreamActions&) -> void;
auto tag_invoke (::boost::json::value_to_tag< StreamActions >, const ::boost::json::value&) -> StreamActions;
}   // namespace libs::events_storage
