#pragma once
/**
\file       fill-buf-edges-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Объявление вспомогательных функции подгтовки буфера к операции свертка
*/

namespace services::dbufs::video::helpers
{
/// Функция синхронизирует окаймление буфера с его содержимым
/// \param[in,out]  buf буфер, выделенный с учетом поддержки операции "свертка"
/// \return         true при успехе
inline auto
fill_edges (IVideoBuf::raw_ptr buf) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf, "null buf");

  ::libs::utility::checks::throw_if (
    false == buf->get_flag (BufFlags::convolution_support),
    "operation topb_convolution_buf not support");

  ::libs::utility::checks::throw_if (
    false == buf->get_flag (BufFlags::convolution_data),
    "data not support convlution");

  const auto    buf_width { buf->get_dim_var (Dims::width) };
  const auto    buf_height { buf->get_dim_var (Dims::height) };
  const auto    buf_stride { buf->get_dim_var (Dims::stride) };
  std::uint8_t* buf_beg { buf->get_buf () + (*buf)[MemVars::offset_data] };

  for (std::uint32_t yindx = 0; yindx < buf_height; ++yindx)
  {
    const std::int32_t xshorts { ::libs::optim::s16bit::conv::consts::bufs::edge_offx / sizeof (std::int16_t) };
    std::uint8_t*      str_buf { buf_beg + buf_stride * yindx };
    auto*              fstrb { ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (str_buf) };
    auto*              bstrb { ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (str_buf - 2) };

    for (std::int32_t xindx = 0; xindx < U3_CAST_INT32 (xshorts); ++xindx)
    {
      bstrb[-xindx] = fstrb[xindx];
    }

    auto* fstrf { ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (str_buf + buf_width * sizeof (std::int16_t) - 2) };
    auto* bstrf { ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (str_buf + buf_width * sizeof (std::int16_t)) };

    for (std::int32_t xindx = 0; xindx < U3_CAST_INT32 (xshorts); ++xindx)
    {
      bstrf[xindx] = fstrf[-xindx];
    }
  }

  for (std::uint32_t yindx = 0; yindx < ::libs::optim::s16bit::conv::consts::bufs::max_core_size_half; ++yindx)
  {
    std::uint8_t* str_buf { buf_beg };
    auto*         fstrb { ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (str_buf + buf_stride * (yindx + 0) - ::libs::optim::s16bit::conv::consts::bufs::edge_offx) };
    auto*         bstrb { ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (str_buf - buf_stride * (yindx + 1) - ::libs::optim::s16bit::conv::consts::bufs::edge_offx) };

    ::libs::utility::mem::mem_copy_raw (fstrb, bstrb, buf_stride);
  }

  for (std::uint32_t yindx = 0; yindx < ::libs::optim::s16bit::conv::consts::bufs::max_core_size_half; ++yindx)
  {
    std::uint8_t* str_buf { buf_beg + buf_stride * buf_height };
    auto*         fstrb { ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (str_buf - buf_stride * (yindx + 1) - ::libs::optim::s16bit::conv::consts::bufs::edge_offx) };
    auto*         bstrb { ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (str_buf + buf_stride * (yindx + 0) - ::libs::optim::s16bit::conv::consts::bufs::edge_offx) };

    ::libs::utility::mem::mem_copy_raw (fstrb, bstrb, buf_stride);
  }
}
}   // namespace services::dbufs::video::helpers
