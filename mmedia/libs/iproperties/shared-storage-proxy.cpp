/**
\file       shared-storage-proxy.cpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "-libs-iproperties-includes-int.hpp"
#include "-libs-iproperties-includes.hpp"
#include "shared-storage-proxy.hpp"

namespace libs::iproperties
{
SharedStorageProxy::SharedStorageProxy () :
  ::libs::utility::proxy::MemProxyBase (
    std::string (::libs::properties::consts::id_shared_mem),
    sizeof (SharedStorage))
{
  // lock_type  lock(mtx_);
  pimpl_ = pshm_->find_or_construct< SharedStorage::ptr > (obj_id_.c_str ()) ();
  ::libs::utility::checks::throw_if (nullptr == pimpl_);
  if (!(*pimpl_))
  {
    *pimpl_.load () = std::make_shared< SharedStorage > ();
  }

  ::libs::utility::checks::throw_if (nullptr == pimpl_);
}


auto
SharedStorageProxy::instance () -> SharedStorageProxy::raw_ptr
{
  static SharedStorageProxy g_inst;
  return &g_inst;
}


auto
SharedStorageProxy::impl () -> syn::ISharedStorage::raw_ptr
{
  // lock_type  lock(mtx_);
  ::libs::utility::checks::throw_if (nullptr == pimpl_);
  ::libs::utility::checks::throw_if (false == (bool) *pimpl_);
  return pimpl_.load ()->get ();
}


SharedStorageProxy::~SharedStorageProxy ()
{
  U3_CALL_TRACE_DBG;
  if (pimpl_)
  {
    ::libs::utility::checks::assert_soft ((bool) pshm_, "empty shared memory object");
    if (pshm_)
    {
      pshm_->destroy< SharedStorage::ptr > (obj_id_.c_str ());
    }
    pimpl_ = nullptr;
  }
}
}   // namespace libs::iproperties
