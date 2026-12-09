#pragma once
/**
\file       list-xml-files-data-event.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_media::events
{
class DataGraphFolderInfoType final
{
  public:
  explicit DataGraphFolderInfoType (
    std::string                             = "",
    const ::libs::core::graph::GraphStates& = ::libs::core::graph::GraphStates::unknown);

  virtual ~DataGraphFolderInfoType () = default;

  std::string                      folder_name_;                                                 //<
  ::libs::core::graph::GraphStates graph_state_ { ::libs::core::graph::GraphStates::unknown };   //<

  private:
  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

/// Событие содержит в себе список доступных xml файлов конфигурации графов обработки данных
/// Данный список может служить как список идентификаторов графов данных для событий ChangeGraphsDataEvent
class ListXmlFilesDataEvent : public BaseDataEvent
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  using data_graph_infos_types = std::list< DataGraphFolderInfoType >;

  U3_ADD_POINTERS_TO_SELF (ListXmlFilesDataEvent)
  U3_ADD_MAKE_SHARED_THIS (ListXmlFilesDataEvent)
  U3_ADD_DELETE_MOVE_COPY (ListXmlFilesDataEvent)

  explicit ListXmlFilesDataEvent (const Acessor& = Acessor (0), data_graph_infos_types = data_graph_infos_types ());
  virtual ~ListXmlFilesDataEvent () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_media/events/list-xml-files-data-event" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  auto get_data_graph_states () const -> const data_graph_infos_types&;
  auto set_data_graph_states (data_graph_infos_types&& src) -> void;

  private:
  // internal types
  U3_ADD_SUPER_CLASS (::libs::events_media::events::BaseDataEvent)

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto load_json_int (const ::boost::json::object&) -> void override;
  auto save_json_int (::boost::json::object&) const -> void override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto copy_int (const IEvent::craw_ptr) -> void override;

  data_graph_infos_types data_graph_states_;   //< Список состояний графов обработки данных
};
}   // namespace libs::events_media::events

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_media::events::DataGraphFolderInfoType);
U3_BOOST_CLASS_EXPORT_KEY (::libs::events_media::events::ListXmlFilesDataEvent);
