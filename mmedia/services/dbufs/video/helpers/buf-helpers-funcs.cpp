/**
\file       buf-helpers-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../-dbufs-includes-int.hpp"
#include "buf-helpers-funcs.hpp"

namespace services::dbufs::video::helpers
{
auto
buf_dimension_equal (const IVideoBuf& lplh, const IVideoBuf& rplh) -> bool
{
  return lplh.get_dim_var (Dims::width) == rplh.get_dim_var (Dims::width) &&
         lplh.get_dim_var (Dims::height) == rplh.get_dim_var (Dims::height) &&
         lplh.get_dim_var (Dims::stride) == rplh.get_dim_var (Dims::stride);
}


auto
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


auto
replace_buf_params (
  IVideoBuf&          buf,
  IVideoBuf::dim_type off_data,
  IVideoBuf::dim_type size_data) -> void
{
  ::libs::utility::checks::throw_if (
    size_data + off_data > buf[MemVars::size_buf],
    U3_FORMAT ("{} {} {}", size_data, off_data, buf[MemVars::size_buf]));

  buf.set_mem_var (MemVars::offset_data, off_data);
  buf.set_mem_var (MemVars::size_data, size_data);
  buf.set_flag (BufFlags::convolution_support, false);
}


auto
reset_edges (IVideoBuf::raw_ptr buf) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf, "null for reset edges");
  if (buf->get_flag (::services::dbufs::BufFlags::empty))
  {
    ::libs::utility::mem::set_buf< std::uint8_t > (buf->get_buf (), 0, (*buf)[MemVars::size_buf]);
    return;
  }

  const auto buf_format { buf->get_format () };
  if (!::libs::utility::uids::is_raw_format (buf_format))
  {
    U3_XLOG_WARN ("try reset compressed format");
    return;
  }

  const auto off_leak { (*buf)[MemVars::offset_data] + (*buf)[MemVars::size_data] };
  ::libs::utility::checks::throw_if ((*buf)[services::dbufs::MemVars::size_buf] < off_leak, "off leak negative");

  //  заполняем начало.
  ::libs::utility::mem::set_buf< std::uint8_t > (buf->get_buf (), 0, (*buf)[MemVars::offset_data]);
  //  заполняем конец.
  ::libs::utility::mem::set_buf< std::uint8_t > (buf->get_buf () + off_leak, 0, (*buf)[MemVars::size_buf] - off_leak);

  const auto height { buf->get_dim_var (Dims::height) };
  const auto data_width { buf->get_dim_var (Dims::width) * ::libs::utility::uids::get_count_bytes_format (buf_format) };
  const auto leak_width { buf->get_dim_var (Dims::stride) - data_width };

  //  заполняем каждый остаток строки.
  for (std::remove_cv< decltype (height) >::type indxy = 0; indxy < height; ++indxy)
  {
    std::uint8_t* str_data { get_line_data_as< std::uint8_t* > (buf, indxy) + data_width };
    ::libs::utility::mem::set_buf< std::uint8_t > (str_data, 0, leak_width);
  }
}


auto
swap_buf_data_by_rows (IVideoBuf::raw_ptr buf) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf, "try fill null buf");
  if (!buf->get_buf () || !(*buf)[MemVars::size_buf] || buf->get_flag (BufFlags::empty))
  {
    return;
  }

  const auto height { buf->get_dim_var (Dims::height) };
  const auto width { buf->get_dim_var (Dims::width) };

  for (std::int32_t top = 0, bottom = height - 1; top < bottom; ++top, --bottom)
  {
    auto topline { get_line_data_as< std::int16_t* > (buf, top) };
    auto bottomline { get_line_data_as< std::int16_t* > (buf, bottom) };
    for (std::uint32_t pix = 0; pix < width; ++pix)
    {
      std::swap (topline[pix], bottomline[pix]);
    }
  }
}
}   // namespace services::dbufs::video::helpers
