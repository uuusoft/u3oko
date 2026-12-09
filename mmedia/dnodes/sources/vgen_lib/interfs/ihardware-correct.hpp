#pragma once
/**
\file       ihardware-correct.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace dnodes::sources::gen_lib::interfs
{
class IHardwareCorrect final : public syn::ICorrectImage
{
  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (IHardwareCorrect)

  IHardwareCorrect ()          = default;
  virtual ~IHardwareCorrect () = default;

  auto
  is_correction_property_update () const -> bool
  {
    return update_;
  }

  auto
  get_correction_property () const -> syn::VideoCorrectProp::craw_ptr
  {
    update_ = false;
    return &prop_;
  }

  private:
  auto
  change_state_int (bool) -> void override
  {
    //  Отключить нельзя, так как функционал напрямую связан с устройством захвата.
  }

  auto
  update_correction_property_int (const syn::VideoCorrectProp::raw_ptr info) -> void override
  {
    prop_.copy (info);
    update_ = true;
  }

  auto
  process_int (
    syn::IVideoBuf::raw_ptr,
    syn::IVideoBuf::raw_ptr,
    syn::IVideoBuf::raw_ptr) -> bool override
  {
    // Вся работа идет аппаратно.
    return false;
  }

  mutable bool          update_ { false };   //< Флаг-признак изменения данных в свойствах
  syn::VideoCorrectProp prop_;               //<
};
}   // namespace dnodes::sources::gen_lib::interfs
