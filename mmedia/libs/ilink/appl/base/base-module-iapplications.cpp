/**
\file       base-module-iapplication.cpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../../-libs-ilink-includes-int.hpp"
#include "../-libs-ilink-appl-includes-int.hpp"
#include "base-module.hpp"

namespace libs::ilink::appl::base
{
auto
BaseModule::appl_init_int (const ::libs::link::appl::InitApplication& info) -> void
{
  ::libs::utility::checks::throw_if (sys_info_, "double init sys_info");
  sys_info_ = ::libs::utility::sys::get_impl ();
}


auto
BaseModule::init_appl_folders_int () -> void
{
  ::libs::utility::checks::throw_if ((bool) paths_, "double init appl folder");
  paths_ = std::make_shared< ::libs::iproperties::appl_paths::AppPaths > ();
  paths_->load_paths (appl_info_);
}


auto
BaseModule::init_appl_data_int () -> void
{
  load_events_props ();
  update_events_props ();
}


auto
BaseModule::init_proxys_int () -> void
{
  ::libs::utility::checks::throw_ifn (
    all2mem_ = syn::BlockMemAllocatorProxy::instance (paths_->get_path (syn::Paths::bins)),
    "null all2mem");

  ::libs::utility::checks::throw_ifn (
    all2buf_ = syn::BufAllocatorProxy::instance (paths_->get_path (syn::Paths::bins)),
    "null all2buf");

  ::libs::utility::checks::throw_ifn (
    all2optim_ = ::libs::proxy::IOptimProxy::instance (paths_->get_path (syn::Paths::bins), "vdd_doptim", "create_impl_vdd_doptim"),
    "null all2optim");

  ::libs::utility::checks::throw_ifn (
    all2events_ = ::libs::proxy::IEventsProxy::instance (paths_->get_path (syn::Paths::bins), "vdd_devents", "create_impl_vdd_devents"),
    "null all2events");

  ::libs::utility::checks::throw_ifn (
    all2gpgpu_ = ::libs::proxy::IGPGPUProxy::instance (paths_->get_path (syn::Paths::bins), "vdd_dgpgpu", "create_impl_vdd_dgpgpu"),
    "null all2gpgpu");

  {
    auto orinfo { ::libs::iproperties::helpers::cast_prop_demons () };

    syn::ISharedProperty::lock_type lock { orinfo->get_sync () };
    orinfo->set_bufs_lockfree (all2buf_);
    orinfo->set_mem_lockfree (all2mem_);
    orinfo->set_optim_lockfree (all2optim_);
    orinfo->set_events_lockfree (all2events_);
    orinfo->set_gpgpu_lockfree (all2gpgpu_);
  }

  appl_event_props_.init ();
}


auto
BaseModule::init_done_int () -> void
{
}


auto
BaseModule::update_catch_funcs_int () -> void
{
}


auto
BaseModule::appl_force_stop_int () -> void
{
  stop_module_ = true;
}
}   // namespace libs::ilink::appl::base
