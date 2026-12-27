/**
\file       info-log-event.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-libs-events-log-includes-int.hpp"
#include "info-log-event.hpp"

namespace libs::events_log::events
{
InfoLogEvent::InfoLogEvent (
  const Acessor&,
  const AppllPartLogInfo& appl,
  std::string             info) :

  info_ (std::move (info)),
  appl_ (appl)
{
  time_ = boost::posix_time::microsec_clock::universal_time ();
}


auto
InfoLogEvent::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return InfoLogEvent::gen_get_mid ();
}


auto
InfoLogEvent::get_appl_info () const -> const AppllPartLogInfo&
{
  return appl_;
}


auto
InfoLogEvent::change_appl_info (
  const AppllPartLogInfo& appl,
  const std::string&      info) -> void
{
  info_ = info;
  appl_ = appl;
}


auto
InfoLogEvent::text (const LogTexts& type) const -> std::string
{
  switch (type)
  {
  case LogTexts::subsys:
    return appl_.subsys_;
  case LogTexts::text:
    return info_;
  case LogTexts::function:
    return appl_.func_;
  case LogTexts::file:
    return appl_.file_;
  case LogTexts::line:
    return std::to_string (appl_.line_);
  case LogTexts::level:
    return to_string (appl_.msg_state_);
  case LogTexts::unknown:
    ::libs::utility::checks::assert_soft (0, "???");
    return "?od";
  }
  return "?od";
}


auto
InfoLogEvent::load_json_int (const ::boost::json::object& obj) -> void
{
  super::load_json_int (obj);
  ::libs::utility::checks::assert_soft (0, "InfoLogEvent::load_json_int:wtf");
}


auto
InfoLogEvent::save_json_int (::boost::json::object& obj) const -> void
{
  super::save_json_int (obj);
  ::libs::utility::checks::assert_soft (0, "InfoLogEvent::save_json_int:wtf");
}


auto
InfoLogEvent::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< InfoLogEvent > (this, deep);
}


auto
InfoLogEvent::copy_int (const IEvent::craw_ptr src) -> void
{
  const auto* dsrc = ::libs::iproperties::helpers::dbg_check_copy_event< InfoLogEvent > (src);
  super::copy_int (src);

  appl_ = dsrc->appl_;
  info_ = dsrc->info_;
  time_ = dsrc->time_;
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
InfoLogEvent::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_logoeventsoBaseLogEvent", super);
  arh& BOOST_SERIALIZATION_NVP (appl_);
  arh& BOOST_SERIALIZATION_NVP (info_);
  arh& BOOST_SERIALIZATION_NVP (time_);

  self_correct ();
}
#endif
}   // namespace libs::events_log::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_log::events::InfoLogEvent);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_log::events::InfoLogEvent);
