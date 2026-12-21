/**
\file       event-bufs-histogram.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../../../-events-base-includes-int.hpp"
#include "event-bufs-histogram.hpp"

namespace libs::events_base::props::videos::generic::histogram
{
EventBufsHistogram::EventBufsHistogram (
  bool              norm,
  std::int32_t      dindx,
  syn::off_buf_type src,
  syn::off_buf_type dst) :

  ::libs::events::buf::EventBufs (src, dst),
  norm_ (norm),
  dindx_ (dindx)
{
}

EventBufsHistogram::EventBufsHistogram (
  const ::libs::events::buf::EventBufs& bufs,
  bool                                  norm,
  std::int32_t                          dindx) :
  ::libs::events::buf::EventBufs (bufs),
  norm_ (norm),
  dindx_ (dindx)
{
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
EventBufsHistogram::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& BOOST_SERIALIZATION_NVP (norm_);
  arh& BOOST_SERIALIZATION_NVP (dindx_);
}
#endif

auto
tag_invoke (
  ::boost::json::value_from_tag tag,
  ::boost::json::value&         jvs,
  const EventBufsHistogram&     src) -> void
{
  ::boost::json::value pjv;
  ::libs::events::buf::tag_invoke (
    tag,
    pjv,
    ::libs::utility::casts::static_cast_helper< const ::libs::events::buf::EventBufs& > (src));

  jvs = { { "parent", pjv },
          { "norm", ::boost::json::value_from (src.norm_) } };
}


auto
tag_invoke (
  ::boost::json::value_to_tag< EventBufsHistogram >,
  const ::boost::json::value& jvs) -> EventBufsHistogram
{
  const auto&                  pobj { jvs.at ("parent").as_object () };
  EventBufsHistogram           ret (::libs::events::buf::tag_invoke (::boost::json::value_to_tag< ::libs::events::buf::EventBufs > (), pobj));
  const ::boost::json::object& obj { jvs.as_object () };

  // ret.convolution_type_ = ::boost::json::value_to< Convs > (obj.at ("convolution_type"));
  // ret.core_size_        = ::libs::utility::json::get_int32 (obj.at ("core_size"));
  // ret.core_vals_        = ::boost::json::value_to< std::vector< std::int16_t > > (obj.at ("core_vals"));
  // ret.core_koeff_       = ::libs::utility::json::get_int32 (obj.at ("core_koeff"));
  ret.norm_ = obj.at ("norm").as_bool ();
  return ret;
}
}   // namespace libs::events_base::props::videos::generic::histogram

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_base::props::videos::generic::histogram::EventBufsHistogram);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_base::props::videos::generic::histogram::EventBufsHistogram);
