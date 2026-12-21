/**
\file       wrapper-user-event.cpp
\date       01.06.2026
\author     Erashov Anton erashov2026@proton.me
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-events-user-includes-int.hpp"
#include "wrapper-user-event.hpp"

namespace libs::events_user::events
{
WrapperUserEvent::WrapperUserEvent (
  const Acessor&              pha,
  ::libs::events::IEvent::ptr msg) :
  int_ (msg)
{
}


auto
WrapperUserEvent::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return WrapperUserEvent::gen_get_mid ();
}


auto
WrapperUserEvent::get_msg () const -> ::libs::events::IEvent::ptr
{
  return int_;
}


auto
WrapperUserEvent::set_msg (::libs::events::IEvent::ptr& msg) -> void
{
  int_ = msg;
}


auto
WrapperUserEvent::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< WrapperUserEvent > (this, deep);
}


auto
WrapperUserEvent::copy_int (const IEvent::craw_ptr src) -> void
{
  const auto* dsrc { ::libs::iproperties::helpers::dbg_check_copy_event< WrapperUserEvent > (src) };
  super::copy_int (src);

  int_ = dsrc->int_;
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
void
WrapperUserEvent::serialize (Archive& arh, const std::uint32_t /* file_version */)
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_useroeventsoBaseUserEvent", super);
  arh& BOOST_SERIALIZATION_NVP (int_);

  self_correct ();
}
#endif
}   // namespace libs::events_user::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_user::events::WrapperUserEvent);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_user::events::WrapperUserEvent);
