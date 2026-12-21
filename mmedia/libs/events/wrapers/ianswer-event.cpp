/**
\file       ianswer-event.cpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-libs-events-includes-int.hpp"
#include "ianswer-event.hpp"

namespace libs::events
{
IAnswerEvent::IAnswerEvent (
  const Acessor& pha,
  IEvent::ptr    val) :
  IWrapBaseEvent (IWrapBaseEvent::Acessor (0), std::move (val))
{
}


auto
IAnswerEvent::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return IAnswerEvent::gen_get_mid ();
}


auto
IAnswerEvent::clone_int (const ::libs::events::Deeps& deep) const -> IEvent::ptr
{
  return ::libs::events::deep_clone< IAnswerEvent > (this, deep);
}


auto
IAnswerEvent::copy_int (const IEvent::craw_ptr src) -> void
{
  ::libs::iproperties::helpers::dbg_check_copy_event< IAnswerEvent > (src);
  super::copy_int (src);
}


#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
IAnswerEvent::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("IWrapBaseEvent", super);
}
#endif
}   // namespace libs::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events::IAnswerEvent);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events::IAnswerEvent);
