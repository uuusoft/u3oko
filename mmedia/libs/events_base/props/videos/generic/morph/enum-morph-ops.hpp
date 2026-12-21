#pragma once
/**
\file       enum-morph-ops.hpp
\date       10.09.2018
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::props::videos::generic::morph
{
enum class MorphOps : std::uint32_t
{
  empty    = 0x00,   //<
  erosion  = 0x01,   //<
  dilation = 0x02,   //<
  binary   = 0x04,   //<
  unknown  = 0xFF    //<
};

auto str2type_morph_op (const std::string&) -> MorphOps;
auto to_string (const MorphOps&) -> const std::string&;
auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const MorphOps&) -> void;
auto tag_invoke (::boost::json::value_to_tag< MorphOps >, const ::boost::json::value&) -> MorphOps;
}   // namespace libs::events_base::props::videos::generic::morph
