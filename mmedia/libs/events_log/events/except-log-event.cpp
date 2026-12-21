/**
\file       except-log-event.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-libs-events-log-includes-int.hpp"
#include "except-log-event.hpp"

namespace libs::events_log::events
{
ExceptLogEvent::ExceptLogEvent (
  const Acessor&,
  const AppllPartLogInfo& appl,
  const std::string&      info) :

  InfoLogEvent (InfoLogEvent::Acessor (0), appl, info)
{
}


auto
ExceptLogEvent::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return ExceptLogEvent::gen_get_mid ();
}


auto
ExceptLogEvent::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< ExceptLogEvent > (this, deep);
}


auto
ExceptLogEvent::copy_int (const IEvent::craw_ptr src) -> void
{
  U3_MARK_UNUSED const auto* dsrc { ::libs::iproperties::helpers::dbg_check_copy_event< ExceptLogEvent > (src) };
  super::copy_int (src);
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
void
ExceptLogEvent::serialize (Archive& arh, const std::uint32_t /* file_version */)
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_logoeventsoInfoLogEvent", super);

  self_correct ();
}
#endif
}   // namespace libs::events_log::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_log::events::ExceptLogEvent);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_log::events::ExceptLogEvent);
