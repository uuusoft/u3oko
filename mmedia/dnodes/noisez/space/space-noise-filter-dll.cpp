/**
\file       space-noise-filter-dll.cpp
\date       26.07.2016
\author     Erashov Anton erashov2026@proton.me
\brief      Файл реализации фильтрации в пространственной области
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
//  #include "memory"
#include "-space-noise-includes-int.hpp"
#include "space-noise-filter-dll.hpp"
#include "mmedia/services/doptim/-doptim-includes.hpp"

namespace dnodes::noisez::space
{
auto
Filter::load_int (
  syn::FilterInfo*                       info,
  const ::pugi::xml_named_node_iterator& node) -> void
{
  init_pts (&info->pts_);
  finfo_.load (node);
  update_impl ();
  impl_->load_int ();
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


auto
Filter::update_impl () -> void
{
  const auto& name { finfo_.rprops_->name_impl_ };
  if ("rang" == name || "default" == name)
  {
    impl_ = std::make_unique< impl::rang::RangFilter > ();
    return;
  }

  U3_LOG_DATA_WRN ("unknown filter impl:{}", name);
  impl_ = std::make_unique< impl::rang::RangFilter > ();
}


auto
Filter::transform_int (syn::TransformInfo& info) -> void
{
  prepare_transform (info);
  if (::libs::events::PropertyUsings::disabled != finfo_.ef_props_.front ()->get_using_state ())
  {
    itransform ();
  }
}


auto
Filter::itransform () -> void
{
  impl_->transform_int (
    id_obj_,
    *transinfo_,
    finfo_,
    pbuf_);
}
}   // namespace dnodes::noisez::space
