/**
\file       cast_events_funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       04.08.2018
*/
#include "../-libs-iproperties-includes-int.hpp"
#include "cast-events-funcs.hpp"

namespace libs::iproperties::helpers
{
auto
get_events_impl () -> ::libs::events::io::IEvents::raw_ptr
{
  auto* events = ::libs::iproperties::helpers::cast_prop_demons ()->get_events_lockfree ();
  ::libs::utility::checks::throw_if (false == (bool) events, "empty events");
  auto* impl = events->impl ();
  ::libs::utility::checks::throw_if (nullptr == impl, "empty events impl");
  return impl;
}


auto
get_pure_event_int (const ::libs::events::IEvent::hid_type& eid) -> ::libs::events::IEvent::ptr
{
  auto* impl = get_events_impl ();
  auto  res  = impl->get (eid);
  ::libs::utility::checks::throw_if (false == (bool) res, U3_FORMAT ("get_pure_event_int {}", eid));
  return res;
}


auto
cast_event_int (const ::libs::events::IEvent::ptr& event, const ::libs::events::IEvent::hid_type& eid) -> void*
{
  if (!event)
  {
    return nullptr;
  }
  auto* impl = get_events_impl ();
  auto* res  = impl->dcast (event.get (), eid);
  return const_cast< void* > (res);
}


auto
cast_event_int (const ::libs::events::IEvent::cptr& event, const ::libs::events::IEvent::hid_type& eid) -> const void*
{
  if (!event)
  {
    return nullptr;
  }
  auto* impl = get_events_impl ();
  auto* res  = impl->dcast (event.get (), eid);
  return res;
}


auto
cast_event_int (::libs::events::IEvent::raw_ptr event, const ::libs::events::IEvent::hid_type& eid) -> void*
{
  if (!event)
  {
    return nullptr;
  }
  auto* impl = get_events_impl ();
  auto* res  = impl->dcast (event, eid);
  return const_cast< void* > (res);
}


auto
cast_event_int (::libs::events::IEvent::craw_ptr event, const ::libs::events::IEvent::hid_type& eid) -> const void*
{
  if (!event)
  {
    return nullptr;
  }
  auto* impl = get_events_impl ();
  auto* res  = impl->dcast (event, eid);
  return res;
}


#if (U3_ENABLED_BOOST_SERIALIZTION)
auto
event2xml (::libs::events::IEvent::ptr& src, std::string& xml) -> bool
{
  auto* impl = get_events_impl ();
  return impl->event2xml (src, xml);
}


auto
event2xml (::libs::events::IEvent::ptr& src) -> std::string
{
  if (!src)
  {
    return "";
  }

  auto* impl { get_events_impl () };

  std::string xml;
  ::libs::utility::checks::throw_if (
    false == impl->event2xml (src, xml),
    U3_FORMAT ("event2xml {}", src->get_mid ()));
  return xml;
}


auto
xml2event (const std::string& xml, ::libs::events::IEvent::ptr& dst) -> bool
{
  auto* impl = get_events_impl ();
  return impl->xml2event (xml, dst);
}


auto
xml2event (const char* xml, ::libs::events::IEvent::ptr& dst) -> bool
{
  auto* impl = get_events_impl ();
  return impl->xml2event (std::string (xml), dst);
}


auto
event2bin (::libs::events::IEvent::ptr& src, std::ostream& bin) -> void
{
  auto* impl { get_events_impl () };
  ::libs::utility::checks::throw_if (
    false == impl->event2bin (src, bin),
    U3_FORMAT ("event2bin {}", src->get_mid ()));
}


auto
bin2event (std::istream& bin, ::libs::events::IEvent::ptr& dst) -> bool
{
  auto* impl = get_events_impl ();
  return impl->bin2event (bin, dst);
}
#endif

auto
clone_event (
  const ::libs::events::IEvent::craw_ptr event,
  const ::libs::events::Deeps&           type) -> ::libs::events::IEvent::ptr
{
  ::libs::utility::checks::throw_if (false == (bool) event);
  auto* impl { get_events_impl () };
  return impl->clone (event, type);
}
}   // namespace libs::iproperties::helpers
