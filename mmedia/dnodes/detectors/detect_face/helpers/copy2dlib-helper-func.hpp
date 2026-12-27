#pragma once
/**
\file       copy2dlib-helper-func.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::detectors::detect_face::helpers
{
template< typename TPixel >
auto
copy2dlib (
  syn::IVideoBuf::raw_ptr  psrc,
  dlib::array2d< TPixel >& img) -> void
{
  const std::size_t width { psrc->get_dim_var (services::dbufs::video::Dims::width) };
  const std::size_t height { psrc->get_dim_var (services::dbufs::video::Dims::height) };

  img.set_size (height, width);

  for (std::size_t indxy { 0 }; indxy < height; ++indxy)
  {
    auto row { img[indxy] };
    auto srow { ::services::dbufs::video::helpers::get_line_const_data_as< const std::int16_t* > (psrc, indxy) };

    for (std::size_t indxx { 0 }; indxx < width; ++indxx)
    {
      auto px { srow[indxx] };
      px         = px < 0 ? 0 : (px > 255 ? 255 : px);
      row[indxx] = ::libs::utility::casts::static_cast_helper< TPixel > (px);
    }
  }
}
}   // namespace dnodes::detectors::detect_face::helpers
