/**
\file       hsl2rgb-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../-doptim-includes-int.hpp"
#include "hsl2rgb-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CHSL2RgbAlg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
#ifdef U3_CPU_X86
  case syn::CpuExts::avx2:
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_avx2);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_avx1);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  // case syn::CpuExts::eecI64:
  case syn::CpuExts::sse3:
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_sse3);
    break;
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_sse2);
    break;
#  if defined(U3_CPU_X86_32)
  case syn::CpuExts::sse1:
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_sse1);
    break;
#  endif
#endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_alu);
    break;
  case syn::CpuExts::usual:
#ifdef U3_CPU_X86
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_sse2);
#elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_neon);
#else
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_alu);
#endif
    break;
#ifdef U3_CPU_ARM
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_neon);
    break;
#endif
  default:
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::s16bit::convert::hsl_vs_rgb::hsl_to_rgb24_alu);
    break;
  }
}
}   // namespace services::doptim::impl::algs
