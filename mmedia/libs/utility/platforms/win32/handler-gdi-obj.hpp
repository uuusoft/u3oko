#pragma once
/**
\file       handler-gdi-obj.hpp
\author     Erashov Anton erashov2026@proton.me
\date       12.05.2022
*/

namespace libs::utility::platforms::win32
{
template< typename TTGDIObj >
class HandlerGdiObj final
{
  public:
  U3_ADD_DELETE_MOVE_COPY (HandlerGdiObj)

  explicit HandlerGdiObj (const TTGDIObj& obj = 0) :
    obj_ (obj)
  {
  }

  ~HandlerGdiObj ()
  {
    libs::utility::platforms::win32::safe_delete_gdi_object< TTGDIObj > (obj_);
  }

  operator bool () const
  {
    return obj_ ? true : false;
  }

  TTGDIObj
  operator* ()
  {
    return obj_;
  }

  void
  change_gdi_object (const TTGDIObj& obj)
  {
    libs::utility::platforms::win32::safe_delete_gdi_object< TTGDIObj > (obj_);
    obj_ = obj;
  }

  private:
  TTGDIObj obj_;   //<
};


class HandlerWindowDC
{
  public:
  U3_ADD_DELETE_MOVE_COPY (HandlerWindowDC)

  explicit HandlerWindowDC (const HWND& hwnd) :
    hwnd_ (hwnd)
  {
    hdc_ = GetDC (hwnd_);
    if (nullptr == hdc_)
    {
      // U3_XLOG_ERROR ("GetDC for window" + PTR_TO-LOG (hwnd_) + VT-OLOG (GetLastError ()));
    }
  }

  ~HandlerWindowDC ()
  {
    if (nullptr == hdc_)
    {
      return;
    }
    if (1 != ReleaseDC (hwnd_, hdc_))
    {
      // U3_XLOG_ERROR ("ReleaseDC for window" + PTR_TO-LOG (hwnd_) + VT-OLOG (GetLastError ()));
    }
  }

  operator bool () const
  {
    return hdc_ ? true : false;
  }

  HDC
  operator* ()
  {
    return hdc_;
  }

  private:
  HWND hwnd_ { 0 };   //<
  HDC  hdc_ { 0 };    //<
};


class HandlerCompatibleDC
{
  public:
  U3_ADD_DELETE_MOVE_COPY (HandlerCompatibleDC)

  explicit HandlerCompatibleDC (HDC hdc) :
    hdc_ (nullptr),
    original_bitmap_ (nullptr)
  {
    ::libs::utility::platforms::win32::throw_ifn (hdc_ = CreateCompatibleDC (hdc), "CreateCompatibleDC");
  }

  ~HandlerCompatibleDC ()
  {
    if (hdc_ && original_bitmap_)
    {
      ::libs::utility::platforms::win32::test (SelectObject (hdc_, original_bitmap_), "SelectObject for original bitmap");
    }

    safe_delete_gdi_object (hdc_);
  }

  HBITMAP
  select_object (HBITMAP obj)
  {
    if (nullptr == original_bitmap_)
    {
      ::libs::utility::platforms::win32::throw_ifn (original_bitmap_ = ::libs::utility::casts::static_cast_helper< HBITMAP > (SelectObject (hdc_, obj)), "SelectObject");
    }
    return original_bitmap_;
  }

  operator bool () const
  {
    return hdc_ ? true : false;
  }

  HDC
  operator* ()
  {
    return hdc_;
  }

  private:
  HDC     hdc_ { 0 };               //<
  HBITMAP original_bitmap_ { 0 };   //<
};
}   // namespace libs::utility::platforms::win32
