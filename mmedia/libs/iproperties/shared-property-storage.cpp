/**
\file       shared-property-storage.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "-libs-iproperties-includes-int.hpp"
#include "shared-property-storage.hpp"

namespace libs::iproperties
{
SharedPropertyStorage::~SharedPropertyStorage ()
{
  lock_type lock (mtx_);
  props_.clear ();
}


auto
SharedPropertyStorage::check (const syn::key_property_type key) const -> bool
{
  lock_type lock (mtx_);
  auto      find { props_.find (key) };
  return find == props_.end () ? false : true;
}


auto
SharedPropertyStorage::get (const syn::key_property_type key) -> syn::ISharedProperty::raw_ptr
{
  lock_type lock (mtx_);
  auto      find { props_.find (key) };

  if (find == props_.end ())
  {
    // Допустимо - может быть такое при инициализации системы
    U3_XLOG_WARN ("get not found:{}", key);
    return nullptr;
  }
  return find->second.get ();
}


auto
SharedPropertyStorage::set_prop (
  const syn::key_property_type     key,
  const syn::ISharedProperty::ptr& ptr) -> void
{
  lock_type lock (mtx_);

  {
    auto checkit { props_.find (key) };
    if (props_.end () != checkit)
    {
      // перезапись допустима только для пустого значения.
      if (checkit->second)
      {
        ::libs::utility::checks::test (!checkit->second, U3_FORMAT ("skip, try change not empty property {}", key));
        return;
      }
    }
  }

  props_[key] = ptr;
}


auto
SharedPropertyStorage::reset_prop (const syn::key_property_type key) -> void
{
  lock_type lock (mtx_);
  props_[key] = syn::ISharedProperty::ptr ();
}
}   // namespace libs::iproperties
