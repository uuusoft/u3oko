/**
\file       dump-bufs-func.cpp
\author     Erashov Anton erashov2026@proton.me
\date       09.03.2022
*/
#include "-libs-bufs-includes-int.hpp"
#include "dump-bufs-func.hpp"

namespace libs::bufs
{
auto
dump (Bufs::craw_ptr bufs, bool only_filled) -> void
{
  if (only_filled && bufs->get_flag (BufsFlags::empty))
  {
    return;
  }

  ::libs::utility::checks::throw_if (nullptr == bufs);

  bufs->enum_bufs (
    [only_filled] (const syn::off_buf_type indx, const syn::IVideoBuf::cptr& buf) -> void {
      ::libs::utility::checks::throw_if (false == (bool) buf);
      if (only_filled && (buf->get_flag (::services::dbufs::BufFlags::empty) || buf->get_flag (::services::dbufs::BufFlags::null)))
      {
        return;
      }
      //::services::dbufs::video::helpers::dump (buf.get (), only_filled);
      return;
    });
}
}   // namespace libs::bufs
