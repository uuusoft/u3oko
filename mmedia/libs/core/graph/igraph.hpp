#pragma once
/**
\file       igraph.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Объявление интерфейса графа обработки данных
*/

namespace libs::core::graph
{
/// Тип для функции-параметра, передающимся при посылки события в граф
using send_func_type = std::function< bool (const NodeId& obj_info, IGraphNode::craw_ptr) >;

/// Интерфейс графа обработки данных. Все функции интерфейса потокобезопасны
class IGraph
{
  friend class ::libs::icore::impl::base::graph::Graph;

  public:
  //  ext types
  using node_ids_type = std::set< NodeId >;   //< EAI-REFACT unordered_set

  U3_ADD_POINTERS_TO_SELF (IGraph)
  U3_ADD_DELETE_MOVE_COPY (IGraph)

  /// Функция конструирования графа из xml файла
  auto
  load (const std::string& file) -> void
  {
    load_int (file);
  }

  /// Функция получения идентификаторов всех объектов в графе
  auto
  get_objs () -> const node_ids_type&
  {
    return get_objs_int ();
  }

  /// Функция посылки события в граф его объектам
  auto
  send_event2obj (const NodeId& id_obj, events::IEvent::ptr& evnt) -> void
  {
    send_event2obj_int (id_obj, evnt);
  }

  /// Функция установки интерфейса для отправки сообщений в лог системы
  auto
  set_logger (::libs::link::ILink::weak_ptr ptr) -> void
  {
    ::libs::utility::checks::throw_if (false == (bool) ptr.lock ());
    set_logger_int (ptr);
  }

  private:
  /// Конструктор, закрытый для определенности, т.к базовый класс с чисто виртуальными функциями
  IGraph () = default;

  /// Деструктор, закрытый, удалить граф может только само ядро
  /// Клиент может только попросить ядро удалить данный граф через сообщение
  virtual ~IGraph () = default;

  //  IGraph interface
  virtual auto load_int (const std::string&) -> void                            = 0;
  virtual auto get_objs_int () -> const node_ids_type&                          = 0;
  virtual auto send_event2obj_int (const NodeId&, events::IEvent::ptr&) -> void = 0;
  virtual auto set_logger_int (::libs::link::ILink::weak_ptr) -> void           = 0;
};
}   // namespace libs::core::graph
