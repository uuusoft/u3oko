/**
\file       ivideo-buf.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/
#include "../-dbufs-includes-int.hpp"
#include "ivideo-buf.hpp"

namespace services::dbufs::video
{
auto
IVideoBuf::set_format (const libs::utility::uids::minor::id_val& idv) -> void
{
  std::scoped_lock lock (threadsan_mtx_);
  set_format_int (idv);
}


auto
IVideoBuf::get_format () const -> libs::utility::uids::minor::id_val
{
  std::scoped_lock lock (threadsan_mtx_);
  return get_format_int ();
}


auto
IVideoBuf::set_dim_var (const Dims& type, dim_type val) -> void
{
  std::scoped_lock lock (threadsan_mtx_);
  set_dim_var_int (type, val);
}


auto
IVideoBuf::get_dim_var (const Dims& type) const -> dim_type
{
  std::scoped_lock lock (threadsan_mtx_);
  return get_dim_var_int (type);
}


auto
IVideoBuf::get_dim_vars () const -> const ::services::dbufs::video::DimVars&
{
  std::scoped_lock lock (threadsan_mtx_);
  return get_dim_vars_int ();
}


auto
IVideoBuf::set_flag (const BufFlags& type, bool val) -> void
{
  std::scoped_lock lock (threadsan_mtx_);
  set_flag_int (type, val);
}


auto
IVideoBuf::get_flag (const BufFlags& type) const -> bool
{
  std::scoped_lock lock (threadsan_mtx_);
  return get_flag_int (type);
}


auto
IVideoBuf::buf_alloc (const AllocParams& info) -> void
{
  std::scoped_lock lock (threadsan_mtx_);
  buf_alloc_int (info);
}


auto
IVideoBuf::flush () -> void
{
  std::scoped_lock lock (threadsan_mtx_);
  flush_int ();
}


auto
IVideoBuf::check (const check_func_type& obj) const -> bool
{
  std::scoped_lock lock (threadsan_mtx_);
  return check_int (obj);
}
}   // namespace services::dbufs::video
