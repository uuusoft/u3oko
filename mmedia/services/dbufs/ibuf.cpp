/**
\file       ibuf.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/
#include "-dbufs-includes-int.hpp"
#include "ibuf.hpp"

namespace services::dbufs
{
auto
IBuf::set_mem_var (
  const MemVars&      type,
  const mem_var_type& val) -> void
{
  set_mem_var_int (type, val);
}


auto
IBuf::operator[] (const MemVars& type) const -> mem_var_type
{
  return get_mem_var_int (type);
}


auto
IBuf::clone (IBuf::ptr& src, float percent) -> void
{
  clone_int (src.get (), percent);
}


auto
IBuf::clone (IBuf::craw_ptr src, float percent) -> void
{
  clone_int (src, percent);
}


auto
IBuf::swap (IBuf& buf) -> void
{
  swap_int (buf);
}


auto
IBuf::get_buf () -> std::uint8_t*
{
  return get_buf_int ();
}


auto
IBuf::get_cbuf () const -> const std::uint8_t*
{
  return get_cbuf_int ();
}
}   // namespace services::dbufs
