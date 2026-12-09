/**
\file       bufs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       16.05.2016
*/
#include "-libs-bufs-includes-int.hpp"
#include "bufs.hpp"

namespace libs::bufs
{
Bufs::Bufs ()
{
  flags_.fill (false);
  flags_[BufsFlags::request2hsl] = true;
  set_flag (BufsFlags::empty, true);
}


auto
Bufs::set_base_index (const syn::off_buf_type indx) -> void
{
  base_buf_index_ = indx;
}


auto
Bufs::get_base_index () const -> syn::off_buf_type
{
  return base_buf_index_;
}


auto
Bufs::reset (bool only_indxs) -> void
{
  if (!only_indxs)
  {
    for (auto& child : childs_)
    {
      auto& cbuf = child.second;
      cbuf->flush ();
    }
  }

  base_buf_index_ = utils::dbufs::video::consts::offs::raw;
  set_flag (BufsFlags::empty, true);
  flags_[BufsFlags::request2hsl] = true;
}


auto
Bufs::operator[] (const syn::off_buf_type indx) -> syn::IVideoBuf::raw_ptr
{
  if (indx == ::utils::dbufs::video::consts::offs::invalid)
  {
    return nullptr;
  }

  auto& ret = childs_[syn::persistent_off_buf_type { indx }];
  if (!ret)
  {
    auto ibuf = ::libs::iproperties::helpers::cast_prop_demons ()->get_bufs_lockfree ();
    ret       = ibuf->impl ()->create (0);
  }
  return ret.get ();
}


auto
Bufs::operator[] (const syn::off_buf_type indx) const -> syn::IVideoBuf::craw_ptr
{
  if (indx == ::utils::dbufs::video::consts::offs::invalid)
  {
    return nullptr;
  }

  auto& ret = childs_[syn::persistent_off_buf_type { indx }];
  if (!ret)
  {
    auto ibuf = ::libs::iproperties::helpers::cast_prop_demons ()->get_bufs_lockfree ();
    ret       = ibuf->impl ()->create (0);
  }
  return ret.get ();
}


auto
Bufs::swap (Bufs& src) noexcept -> void
{
  if (this == &src)
  {
    ::libs::utility::checks::throw_exception ("failed");
    return;
  }

  std::swap (childs_, src.childs_);
  // std::swap( ichilds_, src.ichilds_ );
  std::swap (flags_, src.flags_);
  std::swap (base_buf_index_, src.base_buf_index_);
}


auto
Bufs::clone (const Bufs& src) -> void
{
  if (&src == this)
  {
    ::libs::utility::checks::throw_exception ("failed");
    return;
  }

  auto ibuf = ::libs::iproperties::helpers::cast_prop_demons ()->get_bufs_lockfree ();

  childs_.clear ();

  for (auto& schild : src.childs_)
  {
    auto& dchild = childs_[schild.first];
    if (!schild.second)
    {
      continue;
    }

    dchild = ibuf->impl ()->create (schild.second->get_block () ? schild.second->get_block ()->get_size () : 0);
    dchild->clone (schild.second.get (), 100.0F);
  }

  // ichilds_ = src.ichilds_;
  flags_          = src.flags_;
  base_buf_index_ = src.base_buf_index_;
}


auto
Bufs::set_buf (const syn::off_buf_type indx, syn::IVideoBuf::ptr& buf) -> void
{
  childs_[syn::persistent_off_buf_type { indx }] = buf;
}


auto
Bufs::set_flag (const BufsFlags& key, bool val) -> void
{
  if (BufsFlags::empty != key)
  {
    flags_[key] = val;
    return;
  }

  auto base_buf = (*this)[get_base_index ()];
  if (!base_buf)
  {
    return;
  }

  base_buf->set_flag (::utils::dbufs::BufFlags::empty, val);
}


auto
Bufs::get_flag (const BufsFlags& key) const -> bool
{
  if (BufsFlags::empty != key)
  {
    return flags_[key];
  }

  auto base_buf = (*this)[get_base_index ()];
  if (!base_buf)
  {
    return true;
  }
  return base_buf->get_flag (::utils::dbufs::BufFlags::empty);
}


auto
Bufs::enum_bufs (const enum_bufs_func_type& funct) const -> void
{
  for (const auto& el : childs_)
  {
    funct (el.first, el.second);
  }
}
}   // namespace libs::bufs
