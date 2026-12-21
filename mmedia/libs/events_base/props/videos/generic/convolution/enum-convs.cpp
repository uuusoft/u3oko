/**
\file       enum-convs.cpp
\date       14.06.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../../../-events-base-includes-int.hpp"
#include "enum-convs.hpp"

namespace libs::events_base::props::videos::generic::convolution
{
auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value& jvs,
  const Convs&          src) -> void
{
  jvs = { "convolution_type", std::to_underlying (src) };
}


auto
tag_invoke (
  ::boost::json::value_to_tag< Convs >,
  const ::boost::json::value& jvs) -> Convs
{
  return ::libs::utility::casts::static_cast_helper< Convs > (::libs::utility::json::get_uint32 (jvs));
}
}   // namespace libs::events_base::props::videos::generic::convolution
