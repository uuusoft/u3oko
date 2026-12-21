#pragma once
/**
\file       replace-buf-params-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::dbufs::video::helpers
{
inline auto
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
}   // namespace services::dbufs::video::helpers
