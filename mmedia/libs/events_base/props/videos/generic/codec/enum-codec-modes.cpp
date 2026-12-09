/**
\file       enum-codec-modes.cpp
\date       14.06.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../../../-events-base-includes-int.hpp"
#include "enum-codec-modes.hpp"

namespace libs::events_base::props::videos::generic::codec
{
auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value& jvs,
  const CodecModes&     src) -> void
{
  jvs = { "codec_mode", U3_CAST_UINT32_FORCE (src) };
}


auto
tag_invoke (
  ::boost::json::value_to_tag< CodecModes >,
  const ::boost::json::value& jvs) -> CodecModes
{
  return ::libs::utility::casts::static_cast_helper< CodecModes > (::libs::utility::json::get_uint32 (jvs.at ("codec_mode")));
}


auto
to_string (const CodecModes& val) -> const std::string&
{
  using convert_type = boost::unordered_flat_map< CodecModes, std::string >;

  static const convert_type conv = {
    convert_type::value_type (CodecModes::coder, "coder"),
    convert_type::value_type (CodecModes::decoder, "decoder"),
    convert_type::value_type (CodecModes::unknown, "unknown")
  };

  auto find = conv.find (val);
  if (find == conv.end ())
  {
    find = conv.find (CodecModes::unknown);
  }
  return find->second;
}
}   // namespace libs::events_base::props::videos::generic::codec
