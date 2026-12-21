/**
\file       abs-diff-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../-doptim-includes-int.hpp"
#include "abs-diff-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CAbsDiffAlg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
#ifdef U3_CPU_X86
  case syn::CpuExts::avx2:
    // sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_avx2);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_avx1);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  case syn::CpuExts::sse3:
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_sse2);
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
    break;
#endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
    break;
  case syn::CpuExts::usual:
#ifdef U3_CPU_X86
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_sse2);
#elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
#else
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
#endif
    break;
#ifdef U3_CPU_ARM
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
    break;
#endif
  default:
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
    break;
  }
}
}   // namespace services::doptim::impl::algs
