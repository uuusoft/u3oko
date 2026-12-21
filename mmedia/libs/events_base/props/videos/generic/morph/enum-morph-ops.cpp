/**
\file       enum-morph-ops.cpp
\date       08.03.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../../../-events-base-includes-int.hpp"
#include "enum-morph-ops.hpp"

namespace libs::events_base::props::videos::generic::morph
{
auto
str2type_morph_op (const std::string& val) -> MorphOps
{
  static const boost::unordered_flat_map< std::string, const MorphOps, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> > vals {
    { "erosion", MorphOps::erosion },
    { "dilation", MorphOps::dilation },
    { "binary", MorphOps::binary },
    { "skip", MorphOps::empty },
    { "unknown", MorphOps::unknown }
  };

  auto finger = vals.find (val);
  if (vals.end () == finger)
  {
    ::libs::utility::checks::mark ("failed find morph type");
    finger = vals.find ("skip");
  }
  return finger->second;
}


auto
to_string (const MorphOps& val) -> const std::string&
{
  static const boost::unordered_flat_map< MorphOps, const std::string > vals {
    { MorphOps::erosion, "erosion" },
    { MorphOps::dilation, "dilation" },
    { MorphOps::binary, "binary" },
    { MorphOps::empty, "skip" },
    { MorphOps::unknown, "unknown" }
  };

  auto finger = vals.find (val);
  if (vals.end () == finger)
  {
    ::libs::utility::checks::mark ("failed find name morph type");
    finger = vals.find (MorphOps::empty);
  }
  return finger->second;
}


auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value& jvs,
  const MorphOps&       src) -> void
{
  jvs = { "morph_operation", std::to_underlying (src) };
}


auto
tag_invoke (
  ::boost::json::value_to_tag< MorphOps >,
  const ::boost::json::value& jvs) -> MorphOps
{
  return ::libs::utility::casts::static_cast_helper< MorphOps > (::libs::utility::json::get_uint32 (jvs));
}
}   // namespace libs::events_base::props::videos::generic::morph
