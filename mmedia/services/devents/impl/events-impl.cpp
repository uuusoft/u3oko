/**
\file       events-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       21.07.2017
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../-devents-includes-int.hpp"
#include "events-impl.hpp"

namespace services::devents::impl
{
EventsImpl::EventsImpl ()
{
  lock_type lock { mtx_ };
  // enabled_event_trace_ = true; // debug
  make_event_funcs ();
}


EventsImpl::~EventsImpl ()
{
  U3_CALL_TRACE;
  lock_type lock { mtx_ };
  if (enabled_event_trace_)
  {
    dbg_state_dump ();
  }
}


auto
EventsImpl::get (const hid_type& eid) -> syn::IEvent::ptr
{
  lock_type lock { mtx_ };

  auto itf { gen_func_events_.find (event_id_type { eid }) };
  if (gen_func_events_.end () == itf)
  {
    U3_XLOG_ERROR ("func for create event by id not found:{}", eid);
    return {};
  }

  auto ret { itf->second () };
  ::libs::utility::checks::throw_if (false == (bool) ret);
  auto& [ecreate, eclone] = counters_gen_events_[eid];
  ++ecreate;

  if (enabled_event_trace_)
  {
    if (ecreate >= 1024 && 0 == ecreate % 1024)
    {
      U3_XLOG_DEV ("eid:{} create:{} clone:{}", eid, ecreate, eclone);
    }
  }
  return ret;
}


auto
EventsImpl::clone (
  const syn::IEvent::craw_ptr  src,
  const ::libs::events::Deeps& type) -> syn::IEvent::ptr
{
  auto& [ecreate, eclone] = counters_gen_events_[src->gen_get_mid ()];
  ++eclone;
  return src->clone (type);
}


auto
EventsImpl::dcast (
  syn::IEvent::craw_ptr src,
  const hid_type&       eid) -> const void*
{
  lock_type lock { mtx_ };

  auto itf = cast_func_events_.find (eid);
  if (cast_func_events_.end () == itf)
  {
    U3_LOG_DATA_ERROR ("func for cast id event {} not found", eid);
    return nullptr;
  }

  auto ret = itf->second (src);
  return ret;
}


#if (U3_ENABLED_BOOST_SERIALIZTION)
auto
EventsImpl::event2xml (
  syn::IEvent::ptr& src,
  std::string&      xml) -> bool
{
  ::libs::utility::checks::throw_if (false == (bool) src);
  try
  {
    std::stringstream            istr;
    boost::archive::xml_oarchive xmla (istr, boost::archive::no_header);

    xmla& BOOST_SERIALIZATION_NVP (src);
    xml = istr.str ();
  }
  catch (std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{} get_mid:{}", excpt.what (), src->get_mid ());
    return false;
  }
  return true;
}


auto
EventsImpl::xml2event (
  const std::string& xml,
  syn::IEvent::ptr&  dst) -> bool
{
  std::stringstream            istr (xml);
  boost::archive::xml_iarchive xmla (istr, boost::archive::no_header);

  try
  {
    xmla >> BOOST_SERIALIZATION_NVP (dst);
    ::libs::utility::checks::throw_if (false == (bool) dst);
    dst->sync_txt2val ();
  }
  catch (std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
    return false;
  }
  return true;
}


auto
EventsImpl::event2bin (
  syn::IEvent::ptr& src,
  std::ostream&     bin) -> bool
{
  ::libs::utility::checks::throw_if (nullptr == src);
  try
  {
    boost::archive::binary_oarchive arc (bin);
    arc & src;
  }
  catch (std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{} get_mid:{}", excpt.what (), src->get_mid ());
    return false;
  }
  return true;
}


auto
EventsImpl::bin2event (
  std::istream&     bin,
  syn::IEvent::ptr& dst) -> bool
{
  boost::archive::binary_iarchive arc (bin);
  try
  {
    arc >> dst;
    ::libs::utility::checks::throw_if (false == (bool) dst);
    dst->sync_txt2val ();
  }
  catch (std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
    return false;
  }
  return true;
}
#endif

auto
EventsImpl::dbg_state_dump () -> void
{
  U3_CALL_TRACE;
  for (const auto& [eid, ecnt] : counters_gen_events_)
  {
    U3_XLOG_DEV ("eid:{} create:{} clone:{}", eid, ecnt.first, ecnt.second);
  }
}


auto
EventsImpl::make_event_funcs () -> void
{
  ::libs::utility::checks::throw_ifn (gen_func_events_.empty ());
  ::libs::utility::checks::throw_ifn (cast_func_events_.empty ());

  // add_event<::libs::events::IEvent);
  add_event< ::libs::events::IWrapBaseEvent > ();
  add_event< ::libs::events::IAnswerEvent > ();
  add_event< ::libs::events::IRequestEvent > ();
  add_event< ::libs::events::ISeqEvent > ();
  add_event< ::libs::events::ISyncEvent > ();

  add_event< ::libs::events_base::Event > ();
  add_event< ::libs::events_base::TimedEvent > ();
  add_event< ::libs::events_base::OpsStatusEvent > ();
  add_event< ::libs::events_base::UserIdEvent > ();
  add_event< ::libs::events_base::props::application::ApplicationProp > ();

  add_event< ::libs::events_base::props::base_id::BaseIdProp > ();
  add_event< ::libs::events_base::props::hardware::InfoCPUEvent > ();
  add_event< ::libs::events_base::props::mix_mul::MixMulProp > ();
  add_event< ::libs::events_base::props::modules::log::PropertyLogModuleEvent > ();
  add_event< ::libs::events_base::props::modules::events::PropertyEventsModuleEvent > ();
  add_event< ::libs::events_base::props::modules::storage::PropertyStorageModuleEvent > ();
  add_event< ::libs::events_base::props::terminals::EndPointProp > ();
  add_event< ::libs::events_base::props::videos::generic::morph::VideoMorphologyProp > ();
  add_event< ::libs::events_base::props::videos::generic::codec::VideoCodecProp > ();
  add_event< ::libs::events_base::props::videos::generic::convert::VideoConvertProp > ();
  add_event< ::libs::events_base::props::videos::generic::convolution::VideoConvolutionProp > ();
  add_event< ::libs::events_base::props::videos::generic::correct::VideoCorrectProp > ();
  add_event< ::libs::events_base::props::videos::generic::detect::VideoDetectProp > ();
  add_event< ::libs::events_base::props::videos::generic::driver::LinksVideoDriverProp > ();
  add_event< ::libs::events_base::props::videos::generic::driver::VideoDriverCaptureProp > ();
  add_event< ::libs::events_base::props::videos::generic::driver::VideoDriverProp > ();
  add_event< ::libs::events_base::props::videos::generic::gradient::GradientProp > ();
  add_event< ::libs::events_base::props::videos::generic::histogram::VideoHistogramProp > ();
  add_event< ::libs::events_base::props::videos::generic::motion_est::VideoEstMotionProp > ();
  add_event< ::libs::events_base::props::videos::generic::scaler::VideoScalerProp > ();
  add_event< ::libs::events_base::props::videos::generic::vec2image::Vec2ImageProp > ();
  add_event< ::libs::events_base::props::videos::gens::diff::VideoDiffProp > ();
  add_event< ::libs::events_base::props::videos::noises::freq::FreqVideoNoiseRemoverProp > ();
  add_event< ::libs::events_base::props::videos::noises::space::VideoSpaceNoiseRemoverProp > ();
  add_event< ::libs::events_base::props::videos::noises::space::ext::MedianSpaceFilterProp > ();
  add_event< ::libs::events_base::props::videos::noises::time::VideoTimeNoiseRemoverProp > ();
  add_event< ::libs::events_base::props::videos::noises::time::ext::MedianTimeFilterProp > ();

  add_event< ::libs::events_base::runtime::RuntimeEvent > ();

  add_event< ::libs::events_base::runtime::error::BaseErrorEvent > ();

  add_event< ::libs::events_base::runtime::interf::BaseInterfEvent > ();
  add_event< ::libs::events_base::runtime::interf::InterfBaseIdEvent > ();
  add_event< ::libs::events_base::runtime::interf::InterfCodecImageEvent > ();
  add_event< ::libs::events_base::runtime::interf::InterfCorrectImageEvent > ();
  add_event< ::libs::events_base::runtime::interf::InterfCaptureImageEvent > ();

  add_event< ::libs::events_base::runtime::mem::BuffEvent > ();
  add_event< ::libs::events_base::runtime::mem::BufsEvent > ();
  add_event< ::libs::events_base::runtime::mem::ZipDataEvent > ();

  add_event< ::libs::events_base::runtime::state::ChangeStateProcessEvent > ();
  add_event< ::libs::events_base::runtime::state::ExpandTimesEvent > ();

  add_event< ::libs::events_base::runtime::video::DetectViolation > ();
  add_event< ::libs::events_base::runtime::video::FaceDetect > ();
  add_event< ::libs::events_base::runtime::video::FrameDone > ();
  add_event< ::libs::events_base::runtime::video::SystemSpecificDriverProp > ();

  add_event< ::libs::events_msg::events::BaseEventsMsg > ();
  add_event< ::libs::events_msg::events::WrapperEventsEvent > ();
  add_event< ::libs::events_msg::events::AddEvent2EventsMsg > ();
  add_event< ::libs::events_msg::events::GetEventsFromBase > ();
  add_event< ::libs::events_msg::events::GetDataGraphsEventsMsg > ();
  add_event< ::libs::events_msg::events::UpdateListenerEventsMsg > ();

  add_event< ::libs::events_log::events::ProcessListLogsEvent > ();
  add_event< ::libs::events_log::events::ProcessLogEvent > ();
  add_event< ::libs::events_log::events::BaseLogEvent > ();
  add_event< ::libs::events_log::events::ChangeStateSubSysLogEvent > ();
  add_event< ::libs::events_log::events::ExceptLogEvent > ();
  add_event< ::libs::events_log::events::InfoLogEvent > ();
  add_event< ::libs::events_log::events::WrapperLogEvent > ();

  add_event< ::libs::events_media::events::ListXmlFilesDataEvent > ();
  add_event< ::libs::events_media::events::ChangeGraphsDataEvent > ();
  add_event< ::libs::events_media::events::GetNodesDataEvent > ();
  add_event< ::libs::events_media::events::ListDevicesDataEvent > ();
  add_event< ::libs::events_media::events::ChangeNodeDataEvent > ();
  add_event< ::libs::events_media::events::BaseNodesDataEvent > ();
  add_event< ::libs::events_media::events::BaseDataEvent > ();

  add_event< ::libs::events_http::events::MemResourceHttpEvent > ();
  add_event< ::libs::events_http::events::BaseHttpEvent > ();
  add_event< ::libs::events_http::events::WrapperHttpEvent > ();

  add_event< ::libs::events_storage::events::BaseStorageEvent > ();
  add_event< ::libs::events_storage::events::GetObjects > ();
  add_event< ::libs::events_storage::events::GetRuntimeInfo > ();
  add_event< ::libs::events_storage::events::GetStatisticInfo > ();
  add_event< ::libs::events_storage::events::ReadData > ();
  add_event< ::libs::events_storage::events::WriteData > ();
  add_event< ::libs::events_storage::events::UpdateStream > ();
  add_event< ::libs::events_storage::events::WrapperStorageEvent > ();
  add_event< ::libs::events_storage::events::MemResourceStorageEvent > ();

  add_event< ::libs::events_gui::events::BaseGUIEvent > ();
  add_event< ::libs::events_gui::events::CommandCodeEvent > ();
  add_event< ::libs::events_gui::events::ExitApplEvent > ();
  add_event< ::libs::events_gui::events::MemBlockEvent > ();
  add_event< ::libs::events_gui::events::MouseButtonDownEvent > ();
  add_event< ::libs::events_gui::events::MouseButtonUpEvent > ();
  add_event< ::libs::events_gui::events::SizeChangedEvent > ();
  add_event< ::libs::events_gui::events::UpdateDrawEvent > ();
  add_event< ::libs::events_gui::events::VideoBufEvent > ();


  add_event< ::libs::events_user::events::BaseUserEvent > ();
  add_event< ::libs::events_user::events::GetUsersSessions > ();
  add_event< ::libs::events_user::events::GetUsersList > ();
  add_event< ::libs::events_user::events::WrapperUserEvent > ();

  if (enabled_event_trace_)
  {
    dbg_state_dump ();
  }
}
}   // namespace services::devents::impl
