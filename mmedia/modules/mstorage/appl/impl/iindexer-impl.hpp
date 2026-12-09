#pragma once
/**
\file       iindexer-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       09.08.2018
*/

namespace modules::mstorage::appl::impl
{
class IIndexerImpl
{
  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (IIndexerImpl)
  U3_ADD_DELETE_MOVE_COPY (IIndexerImpl)

  virtual ~IIndexerImpl () = default;

  auto
  set_info (const syn::PathInfo::craw_ptr info) -> void
  {
    set_info_int (info);
  }

  auto
  change_state (const ImplRuns& state) -> void
  {
    if (!change_state_int (state))
    {
      U3_XLOG_ERROR ("change state storage impl:{}", to_string (state));
      return;
    }
    status_ = state;
  }

  auto
  update_stream (syn::UpdateStream::raw_ptr info) -> void
  {
    ::libs::utility::checks::throw_if (nullptr == info);
    update_stream_int (info);
  }

  auto
  get_objects (std::vector< syn::TypeObjectId >& objs) -> void
  {
    get_objects_int (objs);
  }

  protected:
  IIndexerImpl () = default;

  private:
  // IIndexerImpl
  virtual auto get_objects_int (std::vector< syn::TypeObjectId >&) -> void = 0;
  virtual auto change_state_int (const ImplRuns&) -> bool                  = 0;
  virtual auto set_info_int (const syn::PathInfo::craw_ptr) -> void        = 0;
  virtual auto update_stream_int (syn::UpdateStream::raw_ptr) -> void      = 0;

  ImplRuns status_ { ImplRuns::stop };   //<
};
}   // namespace modules::mstorage::appl::impl
