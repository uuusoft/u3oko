/**
\file       base-log-event.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-libs-events-log-includes-int.hpp"
#include "base-log-event.hpp"

namespace libs::events_log::events
{
BaseLogEvent::BaseLogEvent (const BaseLogEvent::Acessor&)
{
}


auto
BaseLogEvent::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return BaseLogEvent::gen_get_mid ();
}


auto
BaseLogEvent::text (const LogTexts& type) const -> std::string
{
  ::libs::utility::checks::throw_exception ("call BaseLogEvent::text");
  return std::string ("BaseLogEvent placeholder");
}


auto
BaseLogEvent::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< BaseLogEvent > (this, deep);
}


auto
BaseLogEvent::copy_int (const IEvent::craw_ptr src) -> void
{
  U3_MARK_UNUSED const auto* dsrc { ::libs::iproperties::helpers::dbg_check_copy_event< BaseLogEvent > (src) };
  super::copy_int (src);
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
void
BaseLogEvent::serialize (Archive& arh, const std::uint32_t /* file_version */)
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_baseoTimedEvent", super);

  self_correct ();
}
#endif
}   // namespace libs::events_log::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_log::events::BaseLogEvent);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_log::events::BaseLogEvent);
