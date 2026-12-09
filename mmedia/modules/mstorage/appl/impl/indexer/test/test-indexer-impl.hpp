#pragma once
/**
\file       test-indexer-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       25.07.2018
*/

namespace modules::mstorage::appl::impl::indexer::test
{
class TestIndexerImpl final : public IIndexerImpl
{
  public:
  TestIndexerImpl () = default;
  virtual ~TestIndexerImpl ();

  private:
  //  IIndexerImpl overrides
  auto get_objects_int (std::vector< syn::TypeObjectId >&) -> void override;
  auto set_info_int (const syn::PathInfo::craw_ptr) -> void override;
  auto change_state_int (const ImplRuns&) -> bool override;
  auto update_stream_int (syn::UpdateStream::raw_ptr) -> void override;

  // internal
  auto update_path () -> void;
  auto load_state () -> void;
  auto save_state () -> void;
  auto open_stream (syn::UpdateStream::raw_ptr) -> void;
  auto close_stream (syn::UpdateStream::raw_ptr) -> void;

  StateTestIndexer::ptr state_ { std::make_shared< StateTestIndexer > () };   //<
  bool                  state_saved_ { true };                                //<
  syn::PathInfo         info_;                                                //<
  std::string           root_path_;                                           //<
};
}   // namespace modules::mstorage::appl::impl::indexer::test
