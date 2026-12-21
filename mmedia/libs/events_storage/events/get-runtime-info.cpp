/**
\file       get-runtime-info.cpp
\author     Erashov Anton erashov2026@proton.me
\date       23.07.2018
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-events-storage-includes-int.hpp"
#include "get-runtime-info.hpp"

namespace libs::events_storage::events
{
GetRuntimeInfo::GetRuntimeInfo (const Acessor& pha)
{
}


auto
GetRuntimeInfo::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return GetRuntimeInfo::gen_get_mid ();
}


auto
GetRuntimeInfo::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< GetRuntimeInfo > (this, deep);
}


void
GetRuntimeInfo::copy_int (const IEvent::craw_ptr src)
{
  const auto* dsrc = ::libs::iproperties::helpers::dbg_check_copy_event< GetRuntimeInfo > (src);
  super::copy_int (src);

  path_id_      = dsrc->path_id_;
  stream_infos_ = dsrc->stream_infos_;
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
void
GetRuntimeInfo::serialize (Archive& arh, const std::uint32_t /* file_version */)
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_storageoeventsoBaseStorageEvent", super);
  arh& BOOST_SERIALIZATION_NVP (path_id_);
  arh& BOOST_SERIALIZATION_NVP (stream_infos_);

  self_correct ();
}
#endif
}   // namespace libs::events_storage::events

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_storage::events::GetRuntimeInfo);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_storage::events::GetRuntimeInfo);
