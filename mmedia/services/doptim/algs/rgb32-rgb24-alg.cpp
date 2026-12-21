/**
\file       rgb32-rgb24-alg.cpp
\date       22.02.2026
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-doptim-includes-int.hpp"
#include "rgb32-rgb24-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CRGB32_RGB24Alg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  sel_.set (::libs::optim::convert::rgb32_rgb24::alu);
}
}   // namespace services::doptim::impl::algs
