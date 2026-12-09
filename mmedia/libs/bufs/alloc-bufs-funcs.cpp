/**
\file       alloc-bufs-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       09.03.2022
*/
#include "-libs-bufs-includes-int.hpp"
#include "alloc-bufs-funcs.hpp"

namespace libs::bufs
{
auto
alloc_buf_at_indx (
  Bufs::raw_ptr           bufs,
  const syn::off_buf_type indx,
  syn::IVideoBuf::raw_ptr src) -> void
{
  if (!src || src->get_flag (::utils::dbufs::BufFlags::empty))
  {
    U3_XLOG_WARN ("try alloc buf from null at indx:{}", indx);
    return;
  }

  syn::IVideoBuf::raw_ptr res { bufs ? (*bufs)[indx] : nullptr };
  ::libs::utility::checks::throw_if (nullptr == bufs || nullptr == res);
  if (utils::dbufs::video::helpers::buf_dimension_equal (*res, *src))
  {
    return;
  }
  // только размеры копируем
  res->clone (src, 0.0F);
}
}   // namespace libs::bufs
