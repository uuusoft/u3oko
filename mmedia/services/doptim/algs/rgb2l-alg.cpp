/**
\file       rgb2l-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../-doptim-includes-int.hpp"
#include "rgb2l-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CRgb2LAlg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
#ifdef U3_CPU_X86
  case syn::CpuExts::avx2:
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_avx2);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_avx1);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  case syn::CpuExts::sse3:
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_sse2);
    break;
  case syn::CpuExts::sse1:
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_sse1);
    break;
#endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_alu);
    break;
  case syn::CpuExts::usual:
#ifdef U3_CPU_X86
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_sse2);
#elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_neon);
#else
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_alu);
#endif
    break;
#ifdef U3_CPU_ARM
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_neon);
    break;
#endif
  default:
    U3_XLOG_WARN ("cpu extension:{}", std::to_underlying (iinfo.ext_));
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::s16bit::convert::l_vs_rgb::rgb24_to_l_alu);
    break;
  }
}
}   // namespace services::doptim::impl::algs
