/**
\file       vcorrect-filter-dll.cpp
\brief      Filter for correct image
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/
#include "-vcorrect-includes-int.hpp"
#include "vcorrect-info-filter-dll.hpp"
#include "vcorrect-filter-dll.hpp"

namespace dnodes::uplifters::vcorrect
{
Filter::Filter ()
{
  finfo_.soft_impl_   = std::make_shared< soft::CorrectImageImpl > ();
  finfo_.active_impl_ = finfo_.soft_impl_;
  finfo_.soft_impl_->update_correction_property (finfo_.rprops_);
}


auto
Filter::load_int (
  syn::FilterInfo*                       info,
  const ::pugi::xml_named_node_iterator& node) -> void
{
  init_pts (&info->pts_);
  finfo_.load (node);
  ::libs::utility::checks::throw_if (finfo_.active_impl_.expired ());
  finfo_.active_impl_.lock ()->update_correction_property (finfo_.rprops_);
}


auto
Filter::transform_int (syn::TransformInfo& info) -> void
{
  prepare_transform (info);

  if (info.frame_events_)
  {
    for (const auto& event : *info.frame_events_)
    {
      auto* devent { ::libs::iproperties::helpers::cast_event< syn::InterfCorrectImageEvent > (event) };
      if (devent)
      {
        U3_LOG_DATA_MARK ("recive syn::InterfCorrectImageEvent -> update properties:{}", devent->is_active ());
        const auto enable_hardware { devent->is_active () && finfo_.rprops_ && (::libs::events_base::SelectorImpls::software != finfo_.rprops_->hint_correct_impl_) };

        finfo_.hardware_impl_ = devent->get_interface ();
        finfo_.active_impl_   = enable_hardware ? finfo_.hardware_impl_ : finfo_.soft_impl_;
        ::libs::utility::checks::throw_if (finfo_.active_impl_.expired ());
        auto impl = finfo_.active_impl_.lock ();
        if (impl)
        {
          impl->update_correction_property (finfo_.rprops_);
        }
      }
    }
  }

  if (::libs::events::PropertyUsings::disabled == finfo_.ef_props_.front ()->get_using_state ())
  {
    return;
  }

  syn::IVideoBuf::raw_ptr h16_buf { (*pbuf_)[services::dbufs::video::consts::offs::hue] };
  syn::IVideoBuf::raw_ptr s16_buf { (*pbuf_)[services::dbufs::video::consts::offs::sat] };
  syn::IVideoBuf::raw_ptr l16_buf { (*pbuf_)[services::dbufs::video::consts::offs::lit] };

  auto impl { finfo_.active_impl_.lock () };
  if (impl)
  {
    impl->process (
      transinfo_,
      id_obj_,
      h16_buf,
      s16_buf,
      l16_buf);
  }
}


auto
Filter::call_int (syn::CallInterfInfo& info) -> void
{
  U3_CALL_TRACE_DBG;
  super::prepare_call (info);
  super::call_gen (info);
}


auto
Filter::stop_int () -> void
{
  finfo_.active_impl_ = finfo_.soft_impl_;
  finfo_.hardware_impl_.reset ();
}


auto
Filter::init_pts (syn::ConnectInfo* info) -> void
{
  info->count_ins_ = 1;
  info->ins_[0].set_info (
    ::libs::icore::impl::base::obj::PointState::enabled,
    ::libs::icore::impl::base::obj::Points::input);

  info->count_outs_ = 1;
  info->outs_[0].set_info (::libs::icore::impl::base::obj::PointState::enabled);
}
}   // namespace dnodes::uplifters::vcorrect
