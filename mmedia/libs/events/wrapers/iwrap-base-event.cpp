/**
\file       iwrap-base-event.cpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-libs-events-includes-int.hpp"
#include "iwrap-base-event.hpp"

namespace libs::events
{
IWrapBaseEvent::IWrapBaseEvent (const Acessor& pha, IEvent::ptr val) :
  int_ (std::move (val))
{
}


auto
IWrapBaseEvent::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return IWrapBaseEvent::gen_get_mid ();
}


auto
IWrapBaseEvent::clone_int (const ::libs::events::Deeps& deep) const -> IEvent::ptr
{
  return ::libs::events::deep_clone< IWrapBaseEvent > (this, deep);
}


auto
IWrapBaseEvent::get_msg () const -> IEvent::ptr
{
  return int_;
}


auto
IWrapBaseEvent::set_msg (IEvent::ptr& msg) -> void
{
  int_ = msg;
}


auto
IWrapBaseEvent::load_json_int (const ::boost::json::object& obj) -> void
{
  // super::load_json_int (obj);
}


auto
IWrapBaseEvent::save_json_int (::boost::json::object& obj) const -> void
{
  // super::save_json_int (obj);
}


auto
IWrapBaseEvent::copy_int (const IEvent::craw_ptr src) -> void
{
  U3_MARK_UNUSED const auto* dsrc { ::libs::iproperties::helpers::dbg_check_copy_event< IWrapBaseEvent > (src) };
  super::copy_int (src);
  int_ = dsrc->int_;
}


#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
IWrapBaseEvent::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("IEvent", super);
  arh& BOOST_SERIALIZATION_NVP (int_);
}
#endif
}   // namespace libs::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events::IWrapBaseEvent);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events::IWrapBaseEvent);
