/**
\file       test-core-icore-funcs.cpp
\date       01.01.2026
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../-libs-icore-includes-int.hpp"
#include "test-core.hpp"

namespace libs::icore::impl::test
{
auto
Core::get_graphs_int (out_wgraphs_type& graphs) -> void
{
}


auto
Core::create_graph_int () -> ::libs::core::graph::IGraph::weak_ptr
{
  return ::libs::core::graph::IGraph::weak_ptr ();
}


auto
Core::delete_graph_int (::libs::core::graph::IGraph::weak_ptr obj) -> bool
{
  return true;
}
}   // namespace libs::icore::impl::test
