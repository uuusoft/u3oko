/**
\file       vcodec-gen-info-filter-dll.cpp
\author     Erashov Anton erashov2026@proton.me
\date       20.05.2017
*/
#include "-vcodec-gen-includes-int.hpp"
#include "vcodec-gen-info-filter-dll.hpp"

namespace dnodes::codecs::vcodec_gen
{
InfoFilter::InfoFilter ()
{
  init ();
}


auto
InfoFilter::init () -> void
{
  frame_counter_ = 0;
  dll_codec_     = nullptr;

  file_info_.reset ();

  rprops_ = ::libs::iproperties::helpers::create_event_in_list< syn::VideoCodecProp > (ef_props_);
  // str2props_.insert ({ ef_props_.front ()->get_mid (), rprops_ });
  str2props_[ef_props_.front ()->get_mid ()] = rprops_;
}


auto
InfoFilter::sync_int (bool force) -> void
{
  fps_.set_fps (rprops_->fps_coder_);

  if (dll_codec_)
  {
    dll_codec_->set_codec_info (rprops_);
  }

  auto impl { active_codec_impl_.lock () };
  if (impl)
  {
    impl->update_codec_property (rprops_);
  }
}
}   // namespace dnodes::codecs::vcodec_gen
