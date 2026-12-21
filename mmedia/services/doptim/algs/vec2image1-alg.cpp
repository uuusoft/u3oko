/**
\file       vec2image1-alg.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../-doptim-includes-int.hpp"
#include "vec2image1-alg.hpp"

namespace services::doptim::impl::algs
{
auto
CVec2Image1Alg::sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void
{
  sel_.set (::libs::optim::s16bit::gen::vec2image1::alu);
}
}   // namespace services::doptim::impl::algs
