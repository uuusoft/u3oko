#pragma once
/**
\file       test0core.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2026
*/

namespace libs::icore::impl::test
{
/// Локальная (внутрипроцессная) реализация внешнего интерфейса ядра
class Core final : public ::libs::core::ICore
{
  public:
  Core () = default;
  virtual ~Core ();

  private:
  //  ::libs::core::ICore impl
  auto create_graph_int () -> ::libs::core::graph::IGraph::weak_ptr override;
  auto get_graphs_int (out_wgraphs_type&) -> void override;
  auto delete_graph_int (::libs::core::graph::IGraph::weak_ptr) -> bool override;
};
}   // namespace libs::icore::impl::test
