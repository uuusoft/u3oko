#pragma once
/**
\file       igpgpu-service.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Объявление интерфейса ядра по обработки данных
*/

namespace libs::gpgpu
{
/// Интерфейс ядра по обработки данных
/// Все функции открытого интерфейса должны быть потокобезопасны
class IGPGPUService
{
  public:
  // ext types
  // using out_wgraphs_type = std::list< graph::IGraph::weak_ptr >;
  U3_ADD_POINTERS_TO_SELF (IGPGPUService)
  U3_ADD_DELETE_MOVE_COPY (IGPGPUService)

  virtual ~IGPGPUService () = default;

#if 0  
  auto
  create_graph () -> graph::IGraph::weak_ptr
  {
    return create_graph_int ();
  }

  auto
  delete_graph (graph::IGraph::weak_ptr obj) -> bool
  {
    return delete_graph_int (obj);
  }

  auto
  get_graphs (out_wgraphs_type& graphs) -> void
  {
    return get_graphs_int (graphs);
  }
#endif

  protected:
  /// Закрытый конструктор, т.к. это базовый класс и его экземпляры не могут существовать
  IGPGPUService () = default;

  private:
  //  IGPGPUService interface
#if 0  
  virtual auto create_graph_int () -> graph::IGraph::weak_ptr     = 0;
  virtual auto get_graphs_int (out_wgraphs_type&) -> void         = 0;
  virtual auto delete_graph_int (graph::IGraph::weak_ptr) -> bool = 0;
#endif
};
}   // namespace libs::gpgpu
