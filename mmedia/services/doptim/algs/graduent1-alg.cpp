/**
\file       graduent1-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../-doptim-includes-int.hpp"
#include "graduent1-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CGraduent1Alg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
#ifdef U3_CPU_X86
  case syn::CpuExts::avx2:
    sel_.set (::libs::optim::s16bit::gen::graduent1::avx2);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::s16bit::gen::graduent1::avx1);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  case syn::CpuExts::sse3:
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::s16bit::gen::graduent1::sse2);
    break;
#endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::s16bit::gen::graduent1::alu);
    break;
  case syn::CpuExts::usual:
#ifdef U3_CPU_X86
    sel_.set (::libs::optim::s16bit::gen::graduent1::sse2);
#elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::s16bit::gen::graduent1::neon);
#else
    sel_.set (::libs::optim::s16bit::gen::graduent1::alu);
#endif
    break;
#ifdef U3_CPU_ARM
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::s16bit::gen::graduent1::neon);
    break;
#endif
  default:
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::s16bit::gen::graduent1::alu);
    break;
  }

  U3_XLOG_DEV ("select gpu:{}", U3_CAST_UINT32_FORCE (iinfo.gpu_));
  switch (iinfo.gpu_)
  {
#if (U3_ENABLED_VULKAN_SUPPORT)
  case syn::GpuExts::vulkan:
    U3_XLOG_DEV ("select gpu support: vulkan");
    sel_.set (::libs::optim::s16bit::gen::graduent1::vulkan);
    break;
#endif
  case syn::GpuExts::opencl:
  case syn::GpuExts::usual:
  case syn::GpuExts::min:
  case syn::GpuExts::max:
  case syn::GpuExts::unknown:
  default:
    break;
  }
}
}   // namespace services::doptim::impl::algs
