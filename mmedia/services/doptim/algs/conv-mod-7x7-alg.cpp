/**
\file       conv-mod-7x7-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../-doptim-includes-int.hpp"
#include "conv-mod-7x7-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CConvMod7x7Alg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
#ifdef U3_CPU_X86
  case syn::CpuExts::avx2:
    // sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_alu);
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_avx2);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_avx1);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  // case syn::CpuExts::eecI64:
  case syn::CpuExts::sse3:
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_sse2);
    break;
#endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_alu);
    break;
  case syn::CpuExts::usual:
#ifdef U3_CPU_X86
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_sse2);
#elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_neon);
#else
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_alu);
#endif
    break;
#ifdef U3_CPU_ARM
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_neon);
    break;
#endif
  default:
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::s16bit::conv::base::c7x7::mod_alu);
    break;
  }
}
}   // namespace services::doptim::impl::algs
