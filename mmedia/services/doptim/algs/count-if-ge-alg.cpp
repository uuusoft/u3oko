/**
\file       count-if-ge-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/
#include "../-doptim-includes-int.hpp"
#include "count-if-ge-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CCountIfGEAlg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
#ifdef U3_CPU_X86
  case syn::CpuExts::avx2:
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::avx2);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::avx1);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  case syn::CpuExts::sse3:
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::sse2);
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::alu);
    break;
#endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::alu);
    break;
  case syn::CpuExts::usual:
#ifdef U3_CPU_X86
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::sse2);
#elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::alu);
#else
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::alu);
#endif
    break;
#ifdef U3_CPU_ARM
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::alu);
    break;
#endif
  default:
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::s16bit::statistics::count_if_ge::alu);
    break;
  }
}
}   // namespace services::doptim::impl::algs
