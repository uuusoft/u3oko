/**
\file       vgen-diff-vgen_diff.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/
#include "-vgen-diff-includes-int.hpp"
#include "vgen-diff-info-filter-dll.hpp"
#include "vgen-diff-filter-dll.hpp"
#include "mmedia/services/doptim/-doptim-includes.hpp"

namespace dnodes::gens::vgen_diff
{
auto
Filter::load_int (
  ::libs::icore::impl::base::obj::FilterInfo* info,
  const ::pugi::xml_named_node_iterator&      node) -> void
{
  init_pts (&info->pts_);
  finfo_.load (node);
  impl_.init ();
  impl_.set_props (finfo_.rprops_);
}


auto
Filter::transform_int (syn::TransformInfo& info) -> void
{
  prepare_transform (info);
  if (::libs::events::PropertyUsings::disabled == finfo_.ef_props_.front ()->get_using_state ())
  {
    return;
  }

  impl_.set_transform_info (transinfo_);
  impl_.itransform (id_obj_, *pbuf_);
  impl_.set_transform_info (nullptr);
}


auto
Filter::call_int (syn::CallInterfInfo& info) -> void
{
  super::prepare_call (info);
  super::call_gen (info);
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
}   // namespace dnodes::gens::vgen_diff
