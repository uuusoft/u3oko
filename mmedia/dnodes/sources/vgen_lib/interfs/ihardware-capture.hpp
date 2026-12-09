#pragma once
/**
\file       ihardware-capture.hpp
\author     Erashov Anton erashov2026@proton.me
\date       15.03.2022
*/

namespace dnodes::sources::gen_lib::interfs
{
class IHardwareCapture final : public syn::ICaptureImage
{
  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (IHardwareCapture)

  IHardwareCapture ()          = default;
  virtual ~IHardwareCapture () = default;

  auto
  is_capture_property_update () const -> bool
  {
    return update_;
  }

  auto
  get_capture_property () const -> syn::VideoDriverCaptureProp::craw_ptr
  {
    update_ = false;
    return &capture_;
  }

  auto
  get_driver_property () const -> syn::VideoDriverProp::craw_ptr
  {
    update_ = false;
    return &vdriver_;
  }

  auto
  get_system_specific_property () const -> syn::SystemSpecificDriverProp::craw_ptr
  {
    update_ = false;
    return &system_specific_;
  }

  private:
  auto
  change_state_int (bool) -> void override
  {
  }

  auto
  update_capture_property_int (const syn::VideoDriverCaptureProp::raw_ptr info) -> void override
  {
    capture_.copy (info);
    update_ = true;
  }

  auto
  update_driver_property_int (const syn::VideoDriverProp::raw_ptr info) -> void override
  {
    vdriver_.copy (info);
    update_ = true;
  }

  auto
  update_system_specific_property_int (const syn::SystemSpecificDriverProp::raw_ptr info) -> void override
  {
    system_specific_.copy (info);
    update_ = true;
  }

  mutable bool                  update_ { false };   //<
  syn::VideoDriverCaptureProp   capture_;            //<
  syn::VideoDriverProp          vdriver_;            //<
  syn::SystemSpecificDriverProp system_specific_;    //<
};
}   // namespace dnodes::sources::gen_lib::interfs
