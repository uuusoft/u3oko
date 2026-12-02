/**
\file       uyvy_rgb24_base.cpp
\author     Erashov Anton erashov2026@proton.me
\date       28.03.2026
*/
#include "mmedia/includes/control-defines-includes.hpp"
#include "mmedia/includes/includes.hpp"
#include "mmedia/libs/optims/optim_convert/-libs-optims-convert-optim-gen-convert-includes-int.hpp"
#include "uyvy_rgb24.hpp"
#include "uyvy_rgb24_int.hpp"

namespace libs::optim::convert::uyvy_rgb24
{
void
get_params (
  ::libs::optim::io::MCallInfo&       info,
  const ::libs::optim::io::ProxyBuf** yuy2,
  ::libs::optim::io::ProxyBuf**       rgb24)
{
  ::libs::utility::checks::throw_ifn (1 == info.srcs_.size (), "src not equal 1");
  ::libs::utility::checks::throw_ifn (1 == info.dsts_.size (), "dsts not equal 1");

  *yuy2  = &info.srcs_[0];
  *rgb24 = &info.dsts_[0];

  ::libs::utility::checks::throw_ifn (*yuy2, "tmpy yuy2");
  ::libs::utility::checks::throw_ifn (rgb24, "empty rgb24");

  (*yuy2)->check ("yuy2 convert::yuy2_rgb24");
  (*rgb24)->check ("rgb24 convert::yuy2_rgb24");
}
}   // namespace libs::optim::convert::uyvy_rgb24
