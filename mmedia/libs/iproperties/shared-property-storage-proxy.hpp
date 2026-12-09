#pragma once
/**
\file       shared-property-storage-proxy.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::iproperties
{
/// Класс для доступа к общим свойствам системы в пределах одного процесса
class SharedPropertyStorageProxy final : protected ::libs::utility::proxy::MemProxyBase
{
  public:
  // ext types
  using create_func_type = syn::ISharedPropertyStorage::raw_ptr ();

  U3_ADD_POINTERS_TO_SELF (SharedPropertyStorageProxy)

  static auto instance () -> SharedPropertyStorageProxy::raw_ptr;
  auto        impl () -> syn::ISharedPropertyStorage::raw_ptr;

  private:
  //  internal typess
  using sync_type = std::mutex;
  using lock_type = std::scoped_lock< sync_type >;

  SharedPropertyStorageProxy ();
  virtual ~SharedPropertyStorageProxy ();

  std::atomic< SharedPropertyStorage::ptr* > pimpl_ { nullptr };   //< Реализация свойств, которая лежит в разделяемой памяти в пределах одного процесса
};
}   // namespace libs::iproperties
