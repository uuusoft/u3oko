/**
\file       link-creator-proxy.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/
#include "-libs-ilink-includes-int.hpp"
#include "impl/-libs-ilink-impl-includes.hpp"
#include "link-creator-proxy.hpp"

namespace libs::ilink
{
LinkCreatorProxy::LinkCreatorProxy () :
  ::libs::utility::proxy::MemProxyBase (
    std::string (::libs::link::consts::text::id_shared_mem_base),
    sizeof (::libs::link::ILinkCreator::ptr))

{
  pimpl_ = pshm_->find_or_construct< ::libs::link::ILinkCreator::ptr > (obj_id_.c_str ()) ();
  if (*pimpl_)
  {
    // allready exist
    return;
  }

  auto*                           ipropos { ::libs::iproperties::helpers::get_shared_prop_os () };
  syn::ISharedProperty::lock_type lock { ipropos->get_sync () };

  auto       mainappl { ipropos->get_appl_lockfree () };
  const auto implname { mainappl->get_messenger_impl () };
  const auto issingle { mainappl->is_single_process () };

  U3_XLOG_MARK ("init link proxy single:{} name:{}", issingle, implname);
  if (issingle)
  {
    if ("fast" == implname)
    {
      *pimpl_ = std::make_shared< impl::oneproc::LinkCreatorImplOneProc > ();
      return;
    }
  }
  else
  {
    if ("anyproc" == implname)
    {
      *pimpl_ = std::make_shared< impl::anyproc::LinkCreatorImplAnyProc > ();
      return;
    }
    else if ("rabbitmq" == implname)
    {
      ::libs::utility::checks::throw_exception (U3_FORMAT ("not implementated {} {}", issingle, implname));
      return;
    }
  }

  ::libs::utility::checks::throw_exception (U3_FORMAT ("unknown impl name:{} for process:{}", implname, issingle));
}


LinkCreatorProxy::~LinkCreatorProxy ()
{
  U3_CALL_TRACE_DBG;
  if (pimpl_)
  {
    ::libs::utility::checks::assert_soft ((bool) pshm_, "empty shared memory object for LinkCreatorProxy");
    if (pshm_)
    {
      pshm_->destroy< ::libs::link::ILinkCreator::ptr > (obj_id_.c_str ());
    }
    pimpl_ = nullptr;
  }
}
}   // namespace libs::ilink
