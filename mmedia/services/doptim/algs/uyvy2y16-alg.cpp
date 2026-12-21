/**
\file       uyvy2y16-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       28.03.2026
*/
#include "../-doptim-includes-int.hpp"
#include "uyvy2y16-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CUYVY2Y16Alg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  switch (iinfo.ext_)
  {
  case syn::CpuExts::alu:
    sel_.set (::libs::optim::convert::uyvy_y16::alu);
    break;
  case syn::CpuExts::usual:
    sel_.set (::libs::optim::convert::uyvy_y16::alu);
    break;
  default:
    ::libs::utility::checks::mark ("failed");
    sel_.set (::libs::optim::convert::uyvy_y16::alu);
    break;
  }
}
}   // namespace services::doptim::impl::algs
