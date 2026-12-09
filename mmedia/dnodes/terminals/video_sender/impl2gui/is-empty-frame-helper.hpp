#pragma once
/**
\file       is-empty-frame-helper.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

// EAI-REFACT remove old shit
namespace dnodes::terminals::video_sender::impl2gui
{
#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
class IsEmptyFrameHelper : public ::libs::link::mem::IHandlerMem
{
  public:
  IsEmptyFrameHelper (Filter* obj) :
    obj_ (obj)
  {
  }

  virtual ~IsEmptyFrameHelper () = default;

  virtual auto
  update (void* pmem) const -> bool override
  {
    return obj_->is_empty_frame (pmem);
  }

  private:
  mutable Filter* obj_ { nullptr };   //<
};
#endif
}   // namespace dnodes::terminals::video_sender::impl2gui
