/**
\file       i420-to-rgb24-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../-doptim-includes-int.hpp"
#include "i420-to-rgb24-alg.hpp"

namespace services::doptim::impl::algs
{
auto
I420ToRgb24Alg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
  switch (iinfo.ext_)
  {
#  if defined(U3_CPU_X86)
  case syn::CpuExts::avx2:
    sel_.set (::libs::optim::convert::nv21_rgb24::alu);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::convert::nv21_rgb24::alu);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  case syn::CpuExts::sse3:
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::convert::nv21_rgb24::alu);
    break;
  case syn::CpuExts::sse1:
    sel_.set (::libs::optim::convert::nv21_rgb24::alu);
    break;
#  endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::convert::nv21_rgb24::alu);
    break;
  case syn::CpuExts::usual:
#  if defined(U3_CPU_X86)
    sel_.set (::libs::optim::convert::nv21_rgb24::alu);
#  elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::convert::nv21_rgb24::neon);
#  else
    sel_.set (::libs::optim::convert::nv21_rgb24::alu);
#  endif
    break;
#  if defined(U3_CPU_ARM)
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::convert::nv21_rgb24::neon);
    break;
#  endif
  default:
    ::libs::utility::checks::mark ("libs.optim.convert.i420_rgb24 alu");
    sel_.set (libs::optim::convert::i420_rgb24::alu);
    break;
  }
#endif
  sel_.set (libs::optim::convert::i420_rgb24::alu);
}
}   // namespace services::doptim::impl::algs
