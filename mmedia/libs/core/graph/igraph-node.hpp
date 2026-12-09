#pragma once
/**
\file       igraph-node.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Объявление интерфейса объекта графа по обработке данных
*/

namespace libs::core::graph
{
/// Интерфейс объекта в графе по обработке данных
class IGraphNode
{
  friend class ::libs::icore::impl::base::graph::Graph;
  friend class ::libs::icore::impl::base::obj::ObjGraph;
  friend class ::libs::icore::impl::base::obj::IGraphNodeExt;

  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (IGraphNode)
  U3_ADD_DELETE_MOVE_COPY (IGraphNode)

  protected:
  /// Функция запроса поддержки интерфейса объектом
  /// \param[in]  id   идентификатор интерфейса
  /// \return     не 0, при успехе
  auto
  query (const ::libs::utility::utils::cuuid& id) -> IInterfGraphObj::raw_ptr
  {
    return query_int (id);
  }

  auto
  send_event2me (events::IEvent::ptr& evnt) -> void
  {
    send_event2me_int (evnt);
  }

  auto
  run () -> void
  {
    run_int ();
  }

  auto
  stop () -> void
  {
    stop_int ();
  }

  private:
  /// Конструктор, закрытый, базовый класс с чисто виртуальными функциями
  IGraphNode () = default;
  /// Деструктор, закрываем, удалить объект может только сам граф или реализации, а не клиент (пусть и по его требованию)
  virtual ~IGraphNode () = default;

  //  IGraphNode interface
  virtual auto query_int (const ::libs::utility::utils::cuuid&) -> IInterfGraphObj::raw_ptr = 0;
  virtual auto send_event2me_int (events::IEvent::ptr&) -> void                             = 0;
  virtual auto run_int () -> void                                                           = 0;
  virtual auto stop_int () -> void                                                          = 0;
};
}   // namespace libs::core::graph
