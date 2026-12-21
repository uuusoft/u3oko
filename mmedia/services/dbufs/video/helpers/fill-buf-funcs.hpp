#pragma once
/**
\file       fill-buf-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::dbufs::video::helpers
{
inline auto
fill (IVideoBuf::raw_ptr buf, std::uint8_t val) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf, "empty buf for fill");
  if (!buf->get_buf () || !(*buf)[MemVars::size_buf])
  {
    return;
  }

  memset (buf->get_buf (), val, (*buf)[MemVars::size_buf]);
}


template< typename TPx >
auto
fill (
  IVideoBuf::raw_ptr                                                    buf,
  const std::function< void (std::uint32_t, std::uint32_t, TPx& val) >& func) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf, "empty buf for fill");
  if (!buf->get_buf () || 0 == (*buf)[MemVars::size_buf] || buf->get_flag (BufFlags::empty))
  {
    return;
  }

  const auto height { buf->get_dim_var (Dims::height) };
  const auto width { buf->get_dim_var (Dims::width) };

  for (std::uint32_t indxy = 0; indxy < height; ++indxy)
  {
    auto line { get_line_data_as< TPx* > (buf, indxy) };
    for (std::uint32_t indxx = 0; indxx < width; ++indxx)
    {
      func (indxx, indxy, line[indxx]);
    }
  }
}


template< typename TPx >
auto
fill_buf (
  IVideoBuf::raw_ptr                                 buf,
  const std::function< void (std::uint32_t, TPx&) >& func) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf, "empty buf for fill");
  const auto size { (*buf)[MemVars::size_data] };
  auto       begbuf { get_buf_as< TPx* > (buf) };

  if (!begbuf || 0 == size || buf->get_flag (BufFlags::null))
  {
    return;
  }

  for (std::uint32_t indx = 0; indx < size; ++indx)
  {
    func (indx, begbuf[indx]);
  }
}


inline auto
raw_copy (
  const std::uint8_t* rbuf,
  std::uint32_t       size,
  IVideoBuf::raw_ptr  buf,
  std::uint32_t       off_dest = 0) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf, "null buf for raw copy");
  ::libs::utility::checks::throw_if (nullptr == rbuf, "null source for raw copy");
  ::libs::utility::checks::throw_if (size <= 0, "zero for raw copy");
  ::libs::utility::checks::throw_if ((*buf)[MemVars::size_buf] < size + off_dest, "size too small");

  buf->set_mem_var (MemVars::size_data, size);
  buf->set_mem_var (MemVars::offset_data, 0);

  ::libs::utility::mem::mem_copy_raw (rbuf, buf->get_buf () + off_dest, size);
}


inline auto
copy_video_buf2vector (
  ::services::dbufs::video::IVideoBuf::raw_ptr buf,
  std::vector< std::uint8_t >&                 out) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf, "null source buf for copy to zip buf");
  auto const raw_buf { buf->get_cbuf () };
  const auto size_buf { (*buf)[services::dbufs::MemVars::size_data] };
  ::libs::utility::checks::throw_if (nullptr == raw_buf);
  ::libs::utility::checks::throw_if (size_buf <= 0);

  if (!raw_buf || !size_buf)
  {
    return;
  }

  out.resize (size_buf);

  ::libs::utility::mem::mem_copy_raw (raw_buf, &out[0], size_buf);
}
}   // namespace services::dbufs::video::helpers
