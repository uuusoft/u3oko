/**
\file       imem-buf.cpp
\author     Erashov Anton erashov2026@proton.me
\date       11.08.2018
*/
#include "-dbufs-includes-int.hpp"
#include "imem-buf.hpp"

namespace services::dbufs
{
auto
IMemBuf::get_block () const -> ::libs::utility::mem::IBlockMem::ptr
{
  return raw_block_;
}


auto
IMemBuf::get_fragments () const -> const fragments_type&
{
  return fragments_;
}


auto
IMemBuf::set_fragments (const fragments_type& src) -> void
{
  fragments_ = src;
}


auto
IMemBuf::resize (const mem_var_type& size) -> void
{
  if (!raw_block_)
  {
    auto _imem = ::libs::iproperties::helpers::cast_prop_demons ()->get_mem_lockfree ()->impl ();
    raw_block_ = _imem->alloc (size);
  }

  ::libs::utility::checks::throw_if (false == (bool) raw_block_, "get empty raw_block_");
  if (raw_block_->get_capacity () < size)
  {
    raw_block_->resize (size);
  }
}


auto
IMemBuf::flush () -> void
{
  mem_vars_[MemVars::size_data] = 0;
  fragments_.clear ();
}


auto
IMemBuf::set_mem_var_int (
  const MemVars& type,
  mem_var_type   val) -> void
{
  switch (type)
  {
  case MemVars::size_data:
    if (val > 0)
    {
      ::libs::utility::checks::throw_ifn (val || raw_block_, "try set size_data to empty raw_block_");
      ::libs::utility::checks::throw_if (
        val > raw_block_->get_capacity (),
        U3_FORMAT (":{} :{}", val, raw_block_->get_capacity ()));
    }
    break;
  case MemVars::offset_data:
    ::libs::utility::checks::throw_ifn (
      val < (*this)[MemVars::size_buf] || 0 == val,
      U3_FORMAT ("offset large size :{} :{}", val, (*this)[MemVars::size_buf]));
    break;
  case MemVars::size_buf:
    U3_XLOG_ERROR ("try set size_buf:{}", val);
    return;
  default:
    break;
  }

  mem_vars_[type] = val;
}


auto
IMemBuf::get_mem_var_int (const ::services::dbufs::MemVars& type) const -> IMemBuf::mem_var_type
{
  switch (type)
  {
  case MemVars::size_buf:
    return raw_block_ ? raw_block_->get_capacity () : 0;
  default:
    break;
  }
  return mem_vars_[type];
}


auto
IMemBuf::get_buf_int () -> std::uint8_t*
{
  ::libs::utility::checks::throw_if (false == (bool) raw_block_);
  return raw_block_->get ();
}


auto
IMemBuf::get_cbuf_int () const -> const std::uint8_t*
{
  ::libs::utility::checks::throw_if (false == (bool) raw_block_);
  return raw_block_->get ();
}


auto
IMemBuf::clone_int (IBuf::craw_ptr isrc, float percent) -> void
{
  auto src { dynamic_cast< IMemBuf::craw_ptr > (isrc) };
  ::libs::utility::checks::throw_if (nullptr == src);
  if (this == src)
  {
    U3_XLOG_WARN ("try clone itself");
    return;
  }

  mem_vars_[MemVars::offset_data] = (*src)[MemVars::offset_data];
  mem_vars_[MemVars::size_buf]    = (*src)[MemVars::size_buf];
  mem_vars_[MemVars::size_data]   = (*src)[MemVars::size_data];

  resize ((*src)[MemVars::size_buf]);

  if (percent <= 0.0F)
  {
    mem_vars_[MemVars::size_data] = 0;
    return;
  }

  if (!src->raw_block_)
  {
    U3_XLOG_WARN ("try empty clone");
    return;
  }

  ::libs::utility::mem::mem_copy_raw (
    src->get_cbuf (),
    get_buf (),
    (*src)[MemVars::size_buf]);

  fragments_ = src->fragments_;
}


auto
IMemBuf::swap_int (IBuf& isrc) -> void
{
  auto& src = dynamic_cast< IMemBuf& > (isrc);
  if (this == &src)
  {
    U3_XLOG_WARN ("try swap itself");
    return;
  }

  std::swap (raw_block_, src.raw_block_);
  std::swap (mem_vars_, src.mem_vars_);
  std::swap (fragments_, src.fragments_);
}
}   // namespace services::dbufs
