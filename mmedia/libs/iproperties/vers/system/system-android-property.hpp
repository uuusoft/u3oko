#pragma once
/**
\file       system-android-property.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#ifdef U3_OS_ANDROID

#  include <android_native_app_glue.h>
#  include <jni.h>
#  include <android/log.h>
#  include <android/asset_manager.h>
#  include <android/asset_manager_jni.h>
#  include "isystem-property.hpp"

namespace libs::iproperties::vers::system
{
// syn
using gui_func_type = auto(android_app*, android_poll_source*) -> bool;

class SystemAndroidProperty final : public ::libs::properties::ISharedProperty
{
  public:
  //  ext types
  using gui_functor_type = std::function< gui_func_type >;
  using IVideoBuf        = ::services::dbufs::video::IVideoBuf;

  U3_ADD_POINTERS_TO_SELF (SystemAndroidProperty)

  SystemAndroidProperty ()
  {
  }

  virtual ~SystemAndroidProperty () = default;

  auto
  get_aappl_lockfree () -> android_app*
  {
    return pappl_;
  }

  auto
  set_aappl_lockfree (android_app* pappl) -> void
  {
    pappl_ = pappl;
  }

  auto
  get_capture_props_lockfree () -> syn::VideoDriverCaptureProp::craw_ptr
  {
    return capture_props_;
  }

  auto
  set_capture_props_lockfree (syn::VideoDriverCaptureProp::craw_ptr capture_props) -> void
  {
    capture_props_ = capture_props;
  }

  auto
  get_buf_lockfree () -> ::services::dbufs::video::IVideoBuf::ptr
  {
    return buf_java2cpp_;
  }

  auto
  set_buf_lockfree (::services::dbufs::video::IVideoBuf::ptr buf) -> void
  {
    buf_java2cpp_ = buf;
  }

  auto
  get_func_gui_lockfree () -> std::function< gui_func_type >
  {
    return pfunc_gui_;
  }

  auto
  set_func_gui_lockfree (std::function< gui_func_type > func) -> void
  {
    pfunc_gui_ = func;
  }

  // EAI-REFACT
  std::atomic_bool work_cycle_ { false };   //<

  private:
  auto
  self_test_int () const -> bool override
  {
    ::libs::utility::checks::throw_if (nullptr == pappl_);
    return !pappl_ ? false : true;
  }

  auto
  cast2top_int () -> void* override
  {
    return this;
  }

  std::atomic< android_app* >                          pappl_ { nullptr };           //<
  std::atomic< syn::VideoDriverCaptureProp::craw_ptr > capture_props_ { nullptr };   //<
  ::services::dbufs::video::IVideoBuf::ptr             buf_java2cpp_;                //<
  gui_functor_type                                     pfunc_gui_;                   //<
};
}   // namespace libs::iproperties::vers::system

#endif
