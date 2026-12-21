/**
\file       buf-event.cpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../-events-base-includes-int.hpp"
#include "buf-event.hpp"

namespace libs::events_base::runtime::mem
{
BuffEvent::BuffEvent (const Acessor& pha)
{
}


BuffEvent::BuffEvent (::services::dbufs::video::IVideoBuf::cptr& buf)
{
  if (buf)
  {
    auto impl = ::libs::utility::checks::ptr (::libs::iproperties::helpers::cast_prop_demons ()->get_bufs_lockfree ()->impl ());

    buf_ = impl->create (buf->get_block () ? buf->get_block ()->get_size () : 0);
    buf_->clone (&*buf, 100.0F);
  }
}


auto
BuffEvent::get_buf () -> ::services::dbufs::video::IVideoBuf::ptr&
{
  return buf_;
}


auto
BuffEvent::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return BuffEvent::gen_get_mid ();
}


auto
BuffEvent::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< BuffEvent > (this, deep);
}


auto
BuffEvent::copy_int (const ::libs::events::IEvent::craw_ptr src) -> void
{
  U3_MARK_UNUSED const auto* dsrc { ::libs::iproperties::helpers::dbg_check_copy_event< BuffEvent > (src) };
  super::copy_int (src);
  ::libs::utility::checks::throw_exception ("unimplemented");
}

#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
template< class Archive >
auto
BuffEvent::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP (super);
  arh& BOOST_SERIALIZATION_NVP (buf_);

  self_correct ();
}
template void BuffEvent::s1erialize< boost::archive::text_iarchive > (boost::archive::text_iarchive& ar, const std::uint32_t);
template void BuffEvent::s1erialize< boost::archive::text_oarchive > (boost::archive::text_oarchive& ar, const std::uint32_t);
#endif
}   // namespace libs::events_base::runtime::mem

// U3_BOOST_CLASS_EXPORT_IMPLEMENT( ::libs::events_base::runtime::mem::BuffEvent );
// U3_BOOST_ADD_SERIALIZE_ARCH( ::libs::events_base::runtime::mem::BuffEvent );
