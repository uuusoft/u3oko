/**
\file       rgb32-rgb24-alu.cpp
\author     Erashov Anton erashov2026@proton.me
\date       22.02.2026
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "mmedia/libs/optims/optim_convert/-libs-optims-convert-optim-gen-convert-includes-int.hpp"
#include "rgb32-rgb24.hpp"

namespace libs::optim::convert::rgb32_rgb24
{
auto
alu (::libs::optim::io::MCallInfo& info) -> void
{
  const auto&         rgb32 { info.srcs_.at (0) };
  auto&               rgb24 { info.dsts_.at (0) };
  const auto          rgb32_bpp { ::libs::utility::uids::get_count_bytes_format (::libs::utility::uids::minor::id_val::rgb32) };
  const auto          rgb24_bpp { ::libs::utility::uids::get_count_bytes_format (::libs::utility::uids::minor::id_val::rgb24) };
  const std::uint8_t* rgb32_buf { rgb32.ubuf () };
  std::uint8_t*       rgb24_buf { rgb24.ubuf () };
  const uint32_t      rgb32_leak { rgb32.stride_ - rgb32.width_ * rgb32_bpp };
  const uint32_t      rgb24_leak { rgb24.stride_ - rgb24.width_ * rgb24_bpp };
  const auto          width { rgb32.width_ };
  const auto          height { rgb32.height_ };

  ::libs::utility::checks::throw_if (rgb32.stride_ < rgb32.width_ * rgb32_bpp);
  ::libs::utility::checks::throw_if (rgb24.stride_ < rgb24.width_ * rgb24_bpp);
  for (std::uint32_t iy = 0U; iy < height; ++iy)
  {
    for (std::uint32_t ix = 0U; ix < width; ++ix)
    {
      rgb24_buf[0] = rgb32_buf[0];
      rgb24_buf[1] = rgb32_buf[1];
      rgb24_buf[2] = rgb32_buf[2];

      rgb32_buf += rgb32_bpp;
      rgb24_buf += rgb24_bpp;
    }
    rgb32_buf = ::libs::utility::mem::move_cptr (rgb32_buf, rgb32_leak);
    rgb24_buf = ::libs::utility::mem::move_ptr (rgb24_buf, rgb24_leak);
  }
}
}   // namespace libs::optim::convert::rgb32_rgb24
