/**
\file       idemons-property.cpp
\date       02.03.2022
\author     Erashov Anton erashov2026@proton.me
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../../-libs-iproperties-includes-int.hpp"
#include "idemons-property.hpp"

namespace libs::iproperties::vers::demon
{
IDemonsProperty::IDemonsProperty () = default;


auto
IDemonsProperty::get_mem_lockfree () const -> syn::BlockMemAllocatorProxy::raw_ptr
{
  ::libs::utility::checks::throw_if (nullptr == all2mem_, "empty all2mem");
  return all2mem_;
}


auto
IDemonsProperty::set_mem_lockfree (syn::BlockMemAllocatorProxy::raw_ptr ptr) -> void
{
  all2mem_ = ptr;
}


auto
IDemonsProperty::get_bufs_lockfree () const -> syn::BufAllocatorProxy::raw_ptr
{
  ::libs::utility::checks::throw_if (nullptr == all2buf_, "empty all2buf");
  return all2buf_;
}


auto
IDemonsProperty::set_bufs_lockfree (syn::BufAllocatorProxy::raw_ptr ptr) -> void
{
  all2buf_ = ptr;
}


auto
IDemonsProperty::get_optim_lockfree () const -> ::libs::proxy::IOptimProxy::raw_ptr
{
  ::libs::utility::checks::throw_if (nullptr == all2optim_, "empty all2optim");
  return all2optim_;
}


auto
IDemonsProperty::set_optim_lockfree (::libs::proxy::IOptimProxy::raw_ptr ptr) -> void
{
  all2optim_ = ptr;
}


auto
IDemonsProperty::get_events_lockfree () const -> ::libs::proxy::IEventsProxy::raw_ptr
{
  ::libs::utility::checks::throw_if (nullptr == all2mevents_, "empty all2mevents");
  return all2mevents_;
}


auto
IDemonsProperty::set_events_lockfree (::libs::proxy::IEventsProxy::raw_ptr ptr) -> void
{
  all2mevents_ = ptr;
}


auto
IDemonsProperty::get_gpgpu_lockfree () const -> ::libs::proxy::IGPGPUProxy*
{
  ::libs::utility::checks::throw_if (nullptr == all2gpgpu_, "empty all2gpgpu");
  return all2gpgpu_;
}


auto
IDemonsProperty::set_gpgpu_lockfree (::libs::proxy::IGPGPUProxy::raw_ptr ptr) -> void
{
  all2gpgpu_ = ptr;
}


auto
IDemonsProperty::self_test_int () const -> bool
{
  ::libs::utility::checks::test (nullptr == all2mem_);
  ::libs::utility::checks::test (nullptr == all2buf_);
  ::libs::utility::checks::test (nullptr == all2optim_);
  ::libs::utility::checks::test (nullptr == all2mevents_);
  ::libs::utility::checks::test (nullptr == all2gpgpu_);
  return all2mem_ && all2buf_ && all2optim_ && all2mevents_ && all2gpgpu_ ? true : false;
}


auto
IDemonsProperty::cast2top_int () -> void*
{
  return this;
}
}   // namespace libs::iproperties::vers::demon
