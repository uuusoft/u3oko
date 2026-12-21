/**
\file       enum-gradients.cpp
\author     Erashov Anton erashov2026@proton.me
\date       14.06.2022
*/
#include "../../../../-events-base-includes-int.hpp"
#include "enum-gradients.hpp"

namespace libs::events_base::props::videos::generic::gradient
{
auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value& jvs,
  const Gradients&      src) -> void
{
  jvs = std::to_underlying (src);
}


auto
tag_invoke (
  ::boost::json::value_to_tag< Gradients >,
  const ::boost::json::value& jvs) -> Gradients
{
  return ::libs::utility::casts::static_cast_helper< Gradients > (::libs::utility::json::get_uint32 (jvs));
}
}   // namespace libs::events_base::props::videos::generic::gradient
