/**
\file       video-sender-filter-dll.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "-video-sender-includes-int.hpp"
#include "video-sender-info-filter.hpp"
#include "video-sender-filter-dll.hpp"

namespace dnodes::terminals::video_sender
{
Filter::Filter ()
{
  senders_[::libs::ilink::consts::id_http]    = std::make_shared< impl2http::Impl2Http > ();
  senders_[::libs::ilink::consts::id_storage] = std::make_shared< impl2storage::Impl2Storage > ();
  senders_[::libs::ilink::consts::id_gui]     = std::make_shared< impl2gui::Impl2Gui > ();

  init_send_funcs ();
}


auto
Filter::init_send_funcs () -> void
{
}


auto
Filter::load_int (
  syn::FilterInfo*                       info,
  const ::pugi::xml_named_node_iterator& node) -> void
{
  init_pts (&info->pts_);
  finfo_.load (node);
}


auto
Filter::call_int (syn::CallInterfInfo& info) -> void
{
  super::prepare_call (info);
  super::call_gen (info);
}


auto
Filter::run_int () -> void
{
}


auto
Filter::stop_int () -> void
{
  if (!finfo_.active_impl_.expired ())
  {
    finfo_.active_impl_.reset ();
  }
}


auto
Filter::init_pts (syn::ConnectInfo* info) -> void
{
  ::libs::utility::checks::throw_if (nullptr == info);
  info->count_ins_ = 1;
  info->ins_[0].set_info (
    ::libs::icore::impl::base::obj::PointState::enabled,
    ::libs::icore::impl::base::obj::Points::input);

  info->count_outs_ = 1;
  info->outs_[0].set_info (::libs::icore::impl::base::obj::PointState::enabled);
}


auto
Filter::process_events (syn::TransformInfo& info) -> void
{
  if (!info.frame_events_)
  {
    return;
  }

  for (const auto& event : *info.frame_events_)
  {
    auto* devent { ::libs::iproperties::helpers::cast_event< ::libs::events_base::runtime::interf::InterfBaseIdEvent > (event) };
    if (devent)
    {
      finfo_.active_impl_ = devent->get_interface ();
      ::libs::utility::checks::throw_if (finfo_.active_impl_.expired ());
    }
  }
}


auto
Filter::default_send_func (
  syn::TransformInfo&                  info,
  const syn::Buff2ModuleInfo::craw_ptr minfo,
  const syn::persisent_id_link_type&   id) -> void
{
  ::libs::utility::checks::throw_if (nullptr == minfo);

  auto*                   linkprops { ::libs::iproperties::helpers::get_prop_links () };
  auto                    helper { linkprops->get_links_lockfree ()[syn::mids::mdata2appl].lock () };
  auto&                   bufs { (**info.ibuf_) };
  const auto&             indx_buf { minfo->indx_buf_ };
  syn::IVideoBuf::raw_ptr send_buf { bufs[indx_buf] };

  if (!send_buf || (*send_buf)[::services::dbufs::MemVars::size_data] <= 0)
  {
    return;
  }

  auto impl { senders_.find (id) };
  if (impl == senders_.end ())
  {
    U3_LOG_DATA_ERROR ("unknown senders, skip send to:{}", id);
    return;
  }

  impl->second->send (finfo_, info, minfo, send_buf);
}
}   // namespace dnodes::terminals::video_sender
