#pragma once
/**
\file       change-graphs-data-event.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::events_media::events
{
/// Событие производит указанное действие над указаным списком xml файлов для графов обработки данных
class ChangeGraphsDataEvent : public BaseDataEvent
{
  private:
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  using id_folder_type         = std::string;
  using id_graphs_storage_type = std::list< id_folder_type >;

  U3_ADD_POINTERS_TO_SELF (ChangeGraphsDataEvent)
  U3_ADD_MAKE_SHARED_THIS (ChangeGraphsDataEvent)
  U3_ADD_DELETE_MOVE_COPY (ChangeGraphsDataEvent)

  explicit ChangeGraphsDataEvent (
    const Acessor&         = Acessor (0),
    const GraphActions&    = GraphActions::get,
    id_graphs_storage_type = id_graphs_storage_type ());

  virtual ~ChangeGraphsDataEvent () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_media/events/change-graphs-data-event" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  auto get_graph_folders () const -> const id_graphs_storage_type&;
  auto set_graph_folders (id_graphs_storage_type& folders) -> void;
  auto get_action () const -> GraphActions;
  auto set_action (const GraphActions& action) -> void;
  auto check () const -> bool;

  private:
  // internal types
  U3_ADD_SUPER_CLASS (::libs::events_media::events::BaseDataEvent)

  id_graphs_storage_type folders_;                        //< Имя директории с XML файлами описания графа обработки данных и набором свойств для обновления параметров узлов графа, после создания
  GraphActions           action_ { GraphActions::get };   //< Действие, которое требуется произвести со списком

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto load_json_int (const ::boost::json::object&) -> void override;
  auto save_json_int (::boost::json::object&) const -> void override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto copy_int (const IEvent::craw_ptr) -> void override;
};
}   // namespace libs::events_media::events

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_media::events::ChangeGraphsDataEvent);
