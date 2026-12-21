#if 0
/**
\file       write-data.cpp
\author     Erashov Anton erashov2026@proton.me
\date       23.07.2018
*/
#  include "mmedia/includes/includes-control-defines.hpp"
#  include "mmedia/includes/includes.hpp"
#  include "../-events-storage-includes-int.hpp"
#  include "write-data.hpp"

namespace libs::events_storage::events
{
WriteData::WriteData (const Acessor& pha)
{
}


auto
WriteData::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return WriteData::gen_get_mid ();
}


void
WriteData::set_stream_id (const stream_id_type& id)
{
  stream_id_ = id;
}


const stream_id_type&
WriteData::get_stream_id () const
{
  return stream_id_;
}


void
WriteData::set_msg (::libs::events::IEvent::ptr& buf)
{
  buf_ = buf;
}


::libs::events::IEvent::ptr
WriteData::get_msg () const
{
  return buf_;
}


::libs::events::IEvent::ptr
WriteData::clone_int (const ::libs::events::Deeps& deep) const
{
  return ::libs::events::deep_clone< WriteData > (this, deep);
}


void
WriteData::copy_int (const IEvent::craw_ptr src)
{
  const auto* dsrc = ::libs::iproperties::helpers::dbg_check_copy_event< WriteData > (src);
  super::copy_int (src);

  stream_id_ = dsrc->stream_id_;
  buf_       = dsrc->buf_;
}

#  if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
void
WriteData::serialize (Archive& arh, const std::uint32_t /* file_version */)
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_storageoeventsoBaseStorageEvent", super);
  arh& BOOST_SERIALIZATION_NVP (stream_id_);
  arh& BOOST_SERIALIZATION_NVP (buf_);

  self_correct ();
}
#  endif
}   // namespace libs::events_storage::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_storage::events::WriteData);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_storage::events::WriteData);
#endif
