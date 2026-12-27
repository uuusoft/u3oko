/**
\file       dgpgpu-dll-main.cpp
\author     Erashov Anton erashov2026@proton.me
\date       21.12.2026
*/
#include "-dgpgpu-includes-int.hpp"

extern "C" BOOST_SYMBOL_EXPORT auto
create_impl_vdd_dgpgpu () -> ::libs::gpgpu::IGPGPUService::raw_ptr
{
  // static ::services::dgpgpu::impl::IGPGPUImpl ret;
  // return &ret;
  static auto impl { ::libs::gpgpu::GPGPUServiceFactory::impl () };
  return impl.get ();
}
