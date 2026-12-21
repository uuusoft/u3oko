#pragma once
/**
\file       ishared-storage.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::properties
{
///  Интерфейс хранилища общих для всей системы свойств
class ISharedStorage
{
  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (ISharedStorage)
  U3_ADD_DELETE_MOVE_COPY (ISharedStorage)

  //  ISharedStorage interface
  virtual auto check (const consts::keys::key_type) const -> bool                           = 0;
  virtual auto get (const consts::keys::key_type) -> ISharedProperty::raw_ptr               = 0;
  virtual auto set_prop (const consts::keys::key_type, const ISharedProperty::ptr&) -> void = 0;
  virtual auto reset_prop (const consts::keys::key_type) -> void                            = 0;

  protected:
  ISharedStorage ()          = default;
  virtual ~ISharedStorage () = default;
};
}   // namespace libs::properties
