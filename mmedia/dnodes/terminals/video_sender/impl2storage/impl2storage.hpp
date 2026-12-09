#pragma once
/**
\file       impl2storage.hpp
\author     Erashov Anton erashov2026@proton.me
\date       14.08.2018
*/

namespace dnodes::terminals::video_sender::impl2storage
{
class Impl2Storage final : public IImplSender
{
  public:
  Impl2Storage () = default;
  virtual ~Impl2Storage ();

  private:
  //  IImplSender overrides
  auto send_int (
    const InfoFilter&,
    const syn::TransformInfo&,
    const syn::Buff2ModuleInfo::craw_ptr,
    syn::IVideoBuf::raw_ptr) -> void override;

  // internal
  auto open_stream () -> void;
  auto close_stream () -> void;

  auto send_message (
    syn::IEvent::ptr&,
    const syn::CallSyncs& = syn::CallSyncs::async,
    const syn::Calls&     = syn::Calls::set) -> void;

  ::libs::events_storage::stream_id_type active_stream_;   //<
};
}   // namespace dnodes::terminals::video_sender::impl2storage
