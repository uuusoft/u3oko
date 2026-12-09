#pragma once
/**
\file       impl2gui.hpp
\author     Erashov Anton erashov2026@proton.me
\date       14.08.2018
*/

namespace dnodes::terminals::video_sender::impl2gui
{
class Impl2Gui final : public IImplSender
{
  public:
  Impl2Gui ()          = default;
  virtual ~Impl2Gui () = default;

  private:
  //  IImplSender overrides
  auto send_int (
    const InfoFilter&,
    const syn::TransformInfo&,
    const syn::Buff2ModuleInfo::craw_ptr,
    syn::IVideoBuf::raw_ptr) -> void override;

  // internal
  auto fill_frame (const syn::TransformInfo&, void*) -> bool;
  auto send_frame (const InfoFilter&, const syn::TransformInfo&, const ::libs::link::ILink::ptr&) -> void;
  auto is_empty_frame (const void*) const -> bool;

  ::libs::link::mem::IBlockFakeMem last_hmem_;      //<
  ::libs::bufs::Bufs::ptr          fast_buf2gui_;   //<
};
}   // namespace dnodes::terminals::video_sender::impl2gui
