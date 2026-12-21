/**
\file       morph-operation-params.cpp
\date       08.03.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../../../-events-base-includes-int.hpp"
#include "morph-operation-params.hpp"

namespace libs::events_base::props::videos::generic::morph
{
MorphOperationParams::MorphOperationParams (
  const MorphOps&    type,
  const std::int32_t size_spot,
  const std::int32_t bound_filling,
  const std::int32_t val_filling) :

  size_spot_ (size_spot),
  bound_filling_ (bound_filling),
  morph_type_ (type),
  val_filling_ (val_filling)
{
}


auto
MorphOperationParams::self_test () const -> bool
{
  if (size_spot_ > 11)
  {
    U3_XLOG_ERROR ("invalid size spot:{}", size_spot_);
    return false;
  }
  return true;
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
MorphOperationParams::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& BOOST_SERIALIZATION_NVP (morph_type_);
  arh& BOOST_SERIALIZATION_NVP (size_spot_);
  arh& BOOST_SERIALIZATION_NVP (bound_filling_);
  arh& BOOST_SERIALIZATION_NVP (val_filling_);
}
#endif

auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value&       jvs,
  const MorphOperationParams& src) -> void
{
  jvs = {
    { "morph_type", std::to_underlying (src.morph_type_) },
    { "size_spot", src.size_spot_ },
    { "bound_filling", src.bound_filling_ },
    { "val_filling", src.val_filling_ }
  };
}


auto
tag_invoke (
  ::boost::json::value_to_tag< MorphOperationParams >,
  const ::boost::json::value& jvs) -> MorphOperationParams
{
  MorphOperationParams ret;

  ret.morph_type_    = ::boost::json::value_to< MorphOps > (jvs.at ("morph_type"));
  ret.size_spot_     = ::libs::utility::json::get_uint32 (jvs.at ("size_spot"));
  ret.bound_filling_ = ::libs::utility::json::get_uint32 (jvs.at ("bound_filling"));
  ret.val_filling_   = ::libs::utility::json::get_uint32 (jvs.at ("val_filling"));
  return ret;
}
}   // namespace libs::events_base::props::videos::generic::morph

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_base::props::videos::generic::morph::MorphOperationParams);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_base::props::videos::generic::morph::MorphOperationParams);
