/**
\file       yuy22rgb-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/
#include "../-doptim-includes-int.hpp"
#include "yuy22rgb-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CYUY22RgbAlg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
#ifdef U3_CPU_X86
  case syn::CpuExts::avx2:
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  case syn::CpuExts::sse3:
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
    break;
  case syn::CpuExts::sse1:
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
    break;
#endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
    break;
  case syn::CpuExts::usual:
#ifdef U3_CPU_X86
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
#elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
    // EAI-REFACT swap U V component
    // sel_.set (::libs::optim::convert::yuy2_rgb24::neon);
#else
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
#endif
    break;
#ifdef U3_CPU_ARM
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
    // EAI-REFACT swap U V component
    // sel_.set (::libs::optim::convert::yuy2_rgb24::neon);
    break;
#endif
  default:
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::convert::yuy2_rgb24::alu);
    break;
  }
}
}   // namespace services::doptim::impl::algs
