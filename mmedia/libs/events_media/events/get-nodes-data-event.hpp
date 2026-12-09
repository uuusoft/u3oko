#pragma once
/**
\file       get-nodes-data-event.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_media::events
{
/// Событие возвращает список узлов указанного графа обработки данных
class GetNodesDataEvent : public BaseNodesDataEvent
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  using node_type       = NodeGraphInfo;
  using nodes_list_type = std::list< node_type >;

  U3_ADD_POINTERS_TO_SELF (GetNodesDataEvent)
  U3_ADD_MAKE_SHARED_THIS (GetNodesDataEvent)
  U3_ADD_DELETE_MOVE_COPY (GetNodesDataEvent)

  explicit GetNodesDataEvent (
    const Acessor&       = Acessor (0),
    const id_graph_type& = "",
    nodes_list_type      = nodes_list_type ());

  virtual ~GetNodesDataEvent () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_media/events/get-nodes-data-event" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  auto get_nodes () const -> const nodes_list_type&;
  auto set_nodes (nodes_list_type&) -> void;
  auto check () const -> bool;

  private:
  // internal types
  U3_ADD_SUPER_CLASS (::libs::events_media::events::BaseNodesDataEvent)

  nodes_list_type nodes_;   //< Списк узлов в графе обработки данных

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

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_media::events::GetNodesDataEvent);
