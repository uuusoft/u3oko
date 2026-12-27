/**
\file       get-properties-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/
#include "../-libs-iproperties-includes-int.hpp"
#include "get-properties-funcs.hpp"

namespace libs::iproperties::helpers
{
auto
get_storage () -> ::libs::properties::ISharedStorage::raw_ptr
{
  auto proxy { SharedStorageProxy::instance () };
  ::libs::utility::checks::throw_if (nullptr == proxy);
  auto impl { proxy->impl () };
  ::libs::utility::checks::throw_if (false == (bool) impl);
  return impl;
}


auto
check_prop (const std::string_view id) -> bool
{
  auto storage { get_storage () };
  if (id.empty () || !storage)
  {
    return false;
  }
  return storage->check (id);
}


auto
get_prop (const std::string_view id) -> ::libs::properties::ISharedProperty::raw_ptr
{
  auto storage { get_storage () };
  ::libs::utility::checks::throw_if (id.empty ());
  ::libs::utility::checks::throw_if (nullptr == storage);
  auto ret { storage->get (id) };
  ::libs::utility::checks::throw_if (nullptr == ret, U3_FORMAT ("{}", id));
  return ret;
}


auto
get_shared_prop_os () -> vers::system::ISystemProperty::raw_ptr
{
  U3_XLOG_DBG ("get_shared_prop_os:{}", ::libs::properties::consts::keys::general);
  auto rprop { get_prop (::libs::properties::consts::keys::general) };
  ::libs::utility::checks::throw_if (nullptr == rprop);
  void* ret { rprop->cast2top () };
  ::libs::utility::checks::throw_if (nullptr == ret, U3_FORMAT ("{}", ::libs::properties::consts::keys::general));
  return ::libs::utility::casts::reinterpret_cast_helper< vers::system::ISystemProperty::raw_ptr > (ret);
}


auto
get_spec_prop_os () -> void*
{
  ::libs::properties::ISharedProperty::raw_ptr rprop = get_prop (::libs::properties::consts::keys::specific);
  ::libs::utility::checks::throw_if (nullptr == rprop);
  void* ret { rprop->cast2top () };
  ::libs::utility::checks::throw_if (nullptr == ret);
  return ret;
}


auto
check_prop_links () -> bool
{
  if (!check_prop (::libs::properties::consts::keys::connects))
  {
    return false;
  }
  ::libs::properties::ISharedProperty::raw_ptr rprop { get_prop (::libs::properties::consts::keys::connects) };
  ::libs::utility::checks::throw_if (nullptr == rprop);
  return rprop->cast2top () ? true : false;
}


auto
get_prop_links () -> ::libs::properties::vers::links::ILinksProperty::raw_ptr
{
  auto rprop { get_prop (::libs::properties::consts::keys::connects) };
  ::libs::utility::checks::throw_if (nullptr == rprop);
  void* ret { rprop->cast2top () };
  ::libs::utility::checks::throw_if (nullptr == ret);
  return ::libs::utility::casts::reinterpret_cast_helper< ::libs::properties::vers::links::ILinksProperty::raw_ptr > (ret);
}


auto
get_prop_demons () -> void*
{
  ::libs::properties::ISharedProperty::raw_ptr rprop = get_prop (::libs::properties::consts::keys::demons);
  ::libs::utility::checks::throw_if (nullptr == rprop);
  void* ret { rprop->cast2top () };
  ::libs::utility::checks::throw_if (nullptr == ret);
  return ret;
}


auto
cast_prop_demons () -> vers::demon::IDemonsProperty::raw_ptr
{
  auto  demon_prop { helpers::get_prop_demons () };
  auto* ret { ::libs::utility::casts::reinterpret_cast_helper< vers::demon::IDemonsProperty::raw_ptr > (demon_prop) };
  ::libs::utility::checks::throw_if (nullptr == demon_prop);
  ::libs::utility::checks::throw_if (nullptr == ret);
  return ret;
}
}   // namespace libs::iproperties::helpers
