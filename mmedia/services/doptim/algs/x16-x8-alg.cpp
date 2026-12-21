/**
\file       x16-x8-alg.cpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-doptim-includes-int.hpp"
#include "x16-x8-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CX16_X8Alg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
#ifdef U3_CPU_X86
  case syn::CpuExts::avx2:
    sel_.set (::libs::optim::convert::x16_x8::alu);
    break;
  case syn::CpuExts::avx1:
    sel_.set (::libs::optim::convert::x16_x8::alu);
    break;
  case syn::CpuExts::sse4_2:
  case syn::CpuExts::sse4_1:
  case syn::CpuExts::sse3:
  case syn::CpuExts::sse2:
    sel_.set (::libs::optim::convert::x16_x8::alu);
    break;
  case syn::CpuExts::sse1:
    sel_.set (::libs::optim::convert::x16_x8::alu);
    break;
#endif
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::convert::x16_x8::alu);
    break;
  case syn::CpuExts::usual:
#ifdef U3_CPU_X86
    sel_.set (::libs::optim::convert::x16_x8::alu);
#elif defined(U3_CPU_ARM)
    sel_.set (::libs::optim::convert::x16_x8::neon);
#else
    sel_.set (::libs::optim::convert::x16_x8::alu);
#endif
    break;
#ifdef U3_CPU_ARM
  case syn::CpuExts::neon:
    sel_.set (::libs::optim::convert::x16_x8::neon);
    break;
#endif
  default:
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::convert::x16_x8::alu);
    break;
  }
}
}   // namespace services::doptim::impl::algs
