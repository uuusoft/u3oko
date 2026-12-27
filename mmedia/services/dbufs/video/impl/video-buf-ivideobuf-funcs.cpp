/**
\file       video-buf-ivideobuf-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/
#include "../../-dbufs-includes-int.hpp"
#include "video-buf.hpp"

namespace services::dbufs::video::impl
{
auto
check_dims (
  const VideoBuf::dim_type width,
  const VideoBuf::dim_type height) -> void
{
  ::libs::utility::checks::throw_if (
    width < consts::min_width,
    U3_FORMAT ("width less {} {}", width, consts::min_width));

  ::libs::utility::checks::throw_if (
    width > consts::max_width,
    U3_FORMAT ("width large {} {}", width, consts::max_width));

  ::libs::utility::checks::throw_if (
    height < consts::min_height,
    U3_FORMAT ("height less {} {}", height, consts::min_height));

  ::libs::utility::checks::throw_if (
    height > consts::max_height,
    U3_FORMAT ("height large {} {}", height, consts::max_height));
}


auto
VideoBuf::set_format_int (const libs::utility::uids::minor::id_val& fid) -> void
{
  params_.minor_ = fid;
}


auto
VideoBuf::get_format_int () const -> libs::utility::uids::minor::id_val
{
  return params_.minor_;
}


auto
VideoBuf::flush_int () -> void
{
  IMemBuf::flush ();

  params_.reset ();
  params_.minor_ = ::libs::utility::uids::minor::id_val::unknown;
  params_.flags_.fill (false);
  params_.geom_dims_[Dims::stride] = 0;
  set_flag_int (BufFlags::empty, true);
}


auto
VideoBuf::set_dim_var_int (
  const Dims& dtype,
  dim_type    dval) -> void
{
  switch (dtype)
  {
  case Dims::stride:
    ::libs::utility::checks::throw_if (dval <= 0);
    ::libs::utility::checks::throw_if (static_cast< syn::IBlockMem::size_type > (dval * get_dim_var_int (Dims::height)) > get_block ()->get_capacity ());
    break;
  default:
    break;
  }
  params_.geom_dims_[dtype] = dval;
}


auto
VideoBuf::get_dim_var_int (const Dims& dtype) const -> VideoBuf::dim_type
{
  return params_.geom_dims_[dtype];
}


auto
VideoBuf::get_dim_vars_int () const -> const ::services::dbufs::video::DimVars&
{
  return params_.geom_dims_;
}


auto
VideoBuf::check_int (const check_func_type& obj) const -> bool
{
  if (get_flag_int (BufFlags::empty))
  {
    return true;
  }

  for (dim_type indxy = 0; indxy < get_dim_var_int (Dims::height); ++indxy)
  {
    const auto* bstr { helpers::get_line_const_data_as< const std::int16_t* > (this, indxy) };
    for (dim_type indxx = 0; indxx < get_dim_var_int (Dims::width); ++indxx)
    {
      if (!obj (indxx, indxy, bstr[indxx]))
      {
        ::libs::utility::checks::mark ("failed");
        return false;
      }
    }
  }
  return true;
}


auto
VideoBuf::set_flag_int (
  const BufFlags& ftype,
  bool            fval) -> void
{
  ::libs::utility::checks::throw_if (ftype >= BufFlags::max_bound);
  switch (ftype)
  {
  case BufFlags::empty: {
    if (fval)
    {
      set_mem_var_int (MemVars::size_data, 0);
    }
    break;
  }
  case BufFlags::null:
  case BufFlags::convolution_support:
  case BufFlags::convolution_data:
    return;   // auto flags
  default:
    break;
  }

  params_.flags_[ftype] = fval;
}


auto
VideoBuf::get_flag_int (const BufFlags& ftype) const -> bool
{
  ::libs::utility::checks::throw_if (ftype >= BufFlags::max_bound);
  switch (ftype)
  {
  case BufFlags::null: {
    return !get_block () || 0 == get_block ()->get_capacity () ? true : false;
  }
  case BufFlags::empty: {
    return get_flag_int (BufFlags::null) ||
               0 == (*this)[MemVars::size_data] ||
               ::libs::utility::uids::minor::id_val::unknown == params_.minor_ ?
             true :
             false;
  }
  case BufFlags::convolution_data: {
    if (get_flag_int (BufFlags::empty))
    {
      return false;
    }
    if ((*this)[MemVars::size_data] < static_cast< mem_var_type > (::libs::optim::s16bit::conv::consts::bufs::max_core_size * get_dim_var_int (Dims::stride)))
    {
      return false;
    }

    const dim_type yoffset { ::libs::optim::s16bit::conv::consts::bufs::max_core_size_half * get_dim_var_int (Dims::stride) };
    const dim_type min_offset { yoffset + ::libs::optim::s16bit::conv::consts::bufs::edge_offx };

    if ((*this)[MemVars::offset_data] < min_offset)
    {
      return false;
    }
    if ((*this)[MemVars::size_buf] < 2 * min_offset + get_dim_var_int (Dims::stride) * get_dim_var_int (Dims::height))
    {
      return false;
    }
    return true;
  }
  default:
    break;
  }
  return params_.flags_[ftype];
}


auto
VideoBuf::buf_alloc_int (const AllocParams& info) -> void
{
  if (DimChecks::enable == info.check_dims_)
  {
    check_dims (info.geom_dims_[Dims::width], info.geom_dims_[Dims::height]);
  }

  params_.minor_     = info.minor_ != ::libs::utility::uids::minor::id_val::unknown ? info.minor_ : params_.minor_;
  params_.geom_dims_ = info.geom_dims_;
  params_.flags_     = info.flags_;

  set_mem_var_int (MemVars::offset_data, 0);

  dim_type   alloc_size { info.force_size_ };
  dim_type   offset_data { 0 };
  dim_type   size_data { 0 };
  dim_type   stride { alloc_size ? info.geom_dims_[Dims::width] : 0 };   //  для явно заданного размера используем переданные параметры, в данном случае ширину.
  const bool conv_support { (0 == alloc_size) && (info.flags_[BufFlags::convolution_support] || info.flags_[BufFlags::convolution_data]) ? true : false };

  if (0 == alloc_size)
  {
    const dim_type px_byte { ::libs::utility::uids::get_count_bytes_format (params_.minor_) };
    const dim_type khresize { ::libs::utility::uids::get_hkoeff_format (params_.minor_) };

    if (conv_support)
    {
      stride      = ::libs::utility::mem::align_value (U3_CAST_UINT32 (info.geom_dims_[Dims::width] * sizeof (std::int16_t) + ::libs::optim::s16bit::conv::consts::bufs::edge_addx), 64U, true);
      offset_data = (::libs::optim::s16bit::conv::consts::bufs::max_core_size_half + 1) * stride + ::libs::optim::s16bit::conv::consts::bufs::edge_offx;
      alloc_size  = offset_data * 2 + info.geom_dims_[Dims::height] * khresize * stride;
    }
    else
    {
      stride      = ::libs::utility::mem::align_value (info.geom_dims_[Dims::stride] ? info.geom_dims_[Dims::stride] : px_byte * info.geom_dims_[Dims::width], 64U, true);
      offset_data = 0;
      alloc_size  = info.geom_dims_[Dims::height] * stride * khresize;
    }
  }

  // дополнительно всегда выделяем снизу несколько строк, чтобы гарантировать нормальную работу деления буфера на рабочие потоки
  alloc_size += stride * ::libs::optim::s16bit::conv::consts::bufs::max_block_align;

  ::libs::utility::checks::throw_if (
    alloc_size <= 0,
    U3_FORMAT ("invalid size {}", alloc_size));

  ::libs::utility::checks::throw_if (
    info.geom_dims_[Dims::stride] > stride,
    U3_FORMAT ("stride too small {} {} {}", info.geom_dims_[Dims::stride], stride, conv_support));

  resize (alloc_size);
  set_mem_var_int (MemVars::size_data, size_data);
  // dim_vars_[Dims::stride] = stride;
  params_.geom_dims_[Dims::stride] = stride;
  set_mem_var_int (MemVars::offset_data, offset_data);

  params_.flags_[BufFlags::convolution_support] = conv_support;
  params_.flags_[BufFlags::empty]               = true;
}


auto
VideoBuf::clone_int (IBuf::craw_ptr isrc, float percent) -> void
{
  auto src { dynamic_cast< VideoBuf::craw_ptr > (isrc) };
  ::libs::utility::checks::throw_if (nullptr == src);
  if (this == src)
  {
    U3_XLOG_WARN ("try clone itself");
    return;
  }

  IMemBuf::clone_int (isrc, percent);

  params_ = src->params_;

  if (!src->get_flag (BufFlags::empty) &&
      (percent > 0.0F) &&
      src->get_flag (BufFlags::convolution_data))
  {
    ::libs::utility::mem::mem_copy_raw (
      src->get_cbuf (),
      get_buf (),
      (*src)[MemVars::size_buf]);

    set_flag_int (BufFlags::convolution_data, true);
  }
}


auto
VideoBuf::swap_int (IBuf& isrc) -> void
{
  auto& src { dynamic_cast< VideoBuf& > (isrc) };
  if (this == &src)
  {
    U3_XLOG_WARN ("try swap itself");
    return;
  }

  IMemBuf::swap_int (isrc);
  params_.swap (src.params_);
}
}   // namespace services::dbufs::video::impl
