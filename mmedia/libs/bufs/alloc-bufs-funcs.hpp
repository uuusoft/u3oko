#pragma once
/**
\file       alloc-bufs-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       15.08.2018
*/

namespace libs::bufs
{
auto alloc_buf_at_indx (
  Bufs::raw_ptr,
  const syn::off_buf_type,
  syn::IVideoBuf::raw_ptr) -> void;
}   // namespace libs::bufs
