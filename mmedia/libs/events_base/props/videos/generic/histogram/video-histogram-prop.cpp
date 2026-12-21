/**
\file       video-histogram-prop.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../../../-events-base-includes-int.hpp"
#include "video-histogram-prop.hpp"

namespace libs::events_base::props::videos::generic::histogram
{
VideoHistogramProp::VideoHistogramProp (const Acessor& pha)
{
  normbufs_.clear ();
  normbufs_.reserve (3);
  normbufs_.emplace_back (true, -1, syn::offs::lit, syn::offs::lit);
  normbufs_.emplace_back (false, -1, syn::offs::sat, syn::offs::sat);
  normbufs_.emplace_back (false, -1, syn::offs::hue, syn::offs::hue);
}


auto
VideoHistogramProp::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return VideoHistogramProp::gen_get_mid ();
}


auto
VideoHistogramProp::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< VideoHistogramProp > (this, deep);
}


auto
VideoHistogramProp::load_json_int (const ::boost::json::object& obj) -> void
{
  super::load_json_int (obj);
  normbufs_ = ::boost::json::value_to< VideoHistogramProp::bufs_type > (obj.at ("normbufs"));
}


auto
VideoHistogramProp::save_json_int (::boost::json::object& obj) const -> void
{
  super::save_json_int (obj);
  obj["normbufs"] = ::boost::json::value_from (normbufs_);
}


auto
VideoHistogramProp::copy_int (const IEvent::craw_ptr src) -> void
{
  const auto* dsrc { ::libs::iproperties::helpers::dbg_check_copy_event< VideoHistogramProp > (src) };
  super::copy_int (src);
  normbufs_ = dsrc->normbufs_;
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
VideoHistogramProp::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_baseoEvent", super);
  arh& BOOST_SERIALIZATION_NVP (normbufs_);

  self_correct ();
}
#endif
}   // namespace libs::events_base::props::videos::generic::histogram

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_base::props::videos::generic::histogram::VideoHistogramProp);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_base::props::videos::generic::histogram::VideoHistogramProp);
