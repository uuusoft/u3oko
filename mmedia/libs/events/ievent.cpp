/**
\file       ievent.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "-libs-events-includes-int.hpp"
#include "ievent.hpp"

namespace libs::events
{
IEvent::IEvent ()
{
}


auto
IEvent::get_mid () const -> const IEvent::hid_type&
{
  return get_mid_int ();
}


auto
IEvent::clone (const ::libs::events::Deeps& deep) const -> IEvent::ptr
{
  return clone_int (deep);
}


auto
IEvent::copy (const IEvent::craw_ptr src) -> void
{
  copy_int (src);
  self_correct ();
}


auto
IEvent::get_using_state () const -> const PropertyUsings&
{
  return state_;
}


auto
IEvent::load_json (const std::string& prop) -> void
{
  U3_CALL_TRACE_DBG;
  ::boost::json::parse_options opt;

  opt.allow_comments        = true;
  opt.allow_trailing_commas = true;
  opt.allow_invalid_utf8    = true;
  opt.allow_invalid_utf16   = true;
  // opt.allow_infinity_and_nan = false;

  auto pr { ::boost::json::parse (prop, {}, opt) };
  auto kind { pr.kind () };
  if (::boost::json::kind::object != kind)
  {
    U3_XLOG_ERROR ("::boost::json::kind::object != kind");
    return;
  }

  const ::boost::json::object& obj { pr.get_object () };
  if (obj.empty ())
  {
    U3_XLOG_ERROR ("obj.empty from prop");
    return;
  }

  state_ = ::libs::utility::casts::static_cast_helper< PropertyUsings > (::libs::utility::json::get_uint32 (obj.at ("libs_events_ievent_state")));
  // property_name_ = obj.at ("libs_events_property_name").as_string ();

  load_json_int (obj);
  self_correct ();
}


auto
IEvent::save_json () const -> std::string
{
  ::boost::json::object val;

  val["libs_events_ievent_state"]  = std::to_underlying (state_);
  val["libs_events_property_name"] = gen_get_mid ();
  // val["libs_events_property_name"] = property_name_;

  save_json_int (val);
  const auto ret { ::boost::json::serialize (val) };
  return ret;
}


auto
IEvent::copy_int (const IEvent::craw_ptr src) -> void
{
  // IEvent::operator= (*src);
  // property_name_ = src->property_name_;
  state_ = src->state_;
}


auto
IEvent::self_correct () -> void
{
  self_correct_int ();
}


auto
IEvent::self_correct_int () -> void
{
}


auto
IEvent::sync_txt2val () -> void
{
  sync_txt2val_int ();
}


auto
IEvent::sync_txt2val_int () -> void
{
}


auto
IEvent::sync_val2txt () -> void
{
  sync_val2txt_int ();
}


auto
IEvent::sync_val2txt_int () -> void
{
}


auto
IEvent::is_failed_int () const -> bool
{
  return false;
}


#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
IEvent::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  // arh& BOOST_SERIALIZATION_NVP (property_name_);
  arh& BOOST_SERIALIZATION_NVP (state_);
}
#endif
}   // namespace libs::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events::IEvent);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events::IEvent);
