/**
\file       video-convolution-prop.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../../../-events-base-includes-int.hpp"
#include "video-convolution-prop.hpp"

namespace libs::events_base::props::videos::generic::convolution
{
VideoConvolutionProp::VideoConvolutionProp (const Acessor& pha)
{
  bufs_.reserve (3);
  bufs_.emplace_back (::services::dbufs::video::consts::offs::lit, ::services::dbufs::video::consts::offs::lit);
  bufs_.emplace_back (::services::dbufs::video::consts::offs::sat, ::services::dbufs::video::consts::offs::sat);
  bufs_.emplace_back (::services::dbufs::video::consts::offs::hue, ::services::dbufs::video::consts::offs::hue);
}


auto
VideoConvolutionProp::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return VideoConvolutionProp::gen_get_mid ();
}


auto
VideoConvolutionProp::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< VideoConvolutionProp > (this, deep);
}


void
VideoConvolutionProp::load_json_int (const ::boost::json::object& obj)
{
  super::load_json_int (obj);
  bufs_ = ::boost::json::value_to< std::vector< BuffVideoConvolutionProp > > (obj.at (::libs::events::buf::consts::node_name));
}


void
VideoConvolutionProp::save_json_int (::boost::json::object& obj) const
{
  super::save_json_int (obj);
  obj[::libs::events::buf::consts::node_name] = ::boost::json::value_from (bufs_);
}


void
VideoConvolutionProp::copy_int (const IEvent::craw_ptr src)
{
  const auto* dsrc = ::libs::iproperties::helpers::dbg_check_copy_event< VideoConvolutionProp > (src);
  super::copy_int (src);
  bufs_ = dsrc->bufs_;
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
void
VideoConvolutionProp::serialize (Archive& arh, const std::uint32_t /* file_version */)
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_baseoEvent", super);
  arh& BOOST_SERIALIZATION_NVP (bufs_);

  self_correct ();
}
#endif
}   // namespace libs::events_base::props::videos::generic::convolution

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_base::props::videos::generic::convolution::VideoConvolutionProp);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_base::props::videos::generic::convolution::VideoConvolutionProp);
