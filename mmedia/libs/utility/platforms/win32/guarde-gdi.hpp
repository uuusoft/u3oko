#pragma once
/**
\file       guarde-gdi.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::utility::platforms::win32
{
template< typename TTypeGDI = HRGN >
class GuardeGDI final
{
  public:
  GuardeGDI () = default;

  ~GuardeGDI ()
  {
    free_handle ();
  }

  const TTypeGDI&
  get_handle () const
  {
    return handle_;
  }

  auto
  free_handle () -> void
  {
    if (!is_valid ())
    {
      return;
    }
    ::libs::utility::platforms::win32::safe_delete_gdi_object (handle_);
    handle_ = 0;
  }

  auto
  is_valid () -> bool
  {
    return (0 != handle_) ? true : false;
  }

  auto
  operator= (const TTypeGDI& handle) -> TTypeGDI&
  {
    free_handle ();
    handle_ = handle;
    return handle_;
  }

  private:
  TTypeGDI handle_ { 0 };   //<

  GuardeGDI (const GuardeGDI&) = delete;
};
}   // namespace libs::utility::platforms::win32
