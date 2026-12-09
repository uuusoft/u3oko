
#pragma once
/**
\file       list-devices-data-event.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
\brief      Объявление интерфейса события для обработки списка устройств системы
*/

namespace libs::events_media::events
{
/// Перечисление доступных типов данных от устройств
enum class DataSources : std::uint32_t
{
  video   = 0x00,   //<  Видео данные
  audio   = 0x01,   //<  Аудио данные
  event   = 0x02,   //<  События данные
  unknown = 0xFF    //<  Не определенно
};

///  Информация о данных устройства
struct DataSourceInfo final {
  public:
  DataSourceInfo (
    std::string        name      = "",
    const DataSources& type      = DataSources::unknown,
    std::int32_t       max_count = 1,
    std::int32_t       number    = 1);

  virtual ~DataSourceInfo () = default;

  std::string  name_;                            //< Имя источника данных
  DataSources  type_ { DataSources::unknown };   //< Тип источника данных
  std::int32_t max_count_ { 1 };                 //< Максимальное количество источников данных с данным именем 0 - не ограниченно
  std::int32_t number_ { 1 };                    //< Номер источника данных

  private:
  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

/// Событие содержит в себе список устройств захвата данных в системе
class ListDevicesDataEvent : public BaseDataEvent
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  using src_infos_type    = std::vector< DataSourceInfo >;
  using src_devinfos_type = std::vector< src_infos_type >;
  using src_name_type     = std::string;
  using src_names_type    = std::vector< src_name_type >;

  U3_ADD_POINTERS_TO_SELF (ListDevicesDataEvent)
  U3_ADD_MAKE_SHARED_THIS (ListDevicesDataEvent)
  U3_ADD_DELETE_MOVE_COPY (ListDevicesDataEvent)

  explicit ListDevicesDataEvent (
    const Acessor&    = Acessor (0),
    src_names_type    = src_names_type (),
    src_devinfos_type = src_devinfos_type ());

  virtual ~ListDevicesDataEvent () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_media/events/list-devices-data-event" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  auto get_source_dll_names () const -> const ListDevicesDataEvent::src_names_type&;
  auto set_source_dll_names (ListDevicesDataEvent::src_names_type&&) -> void;
  auto get_devices_for_dll (std::size_t) const -> const ListDevicesDataEvent::src_infos_type&;
  auto set_devices_for_dll (std::size_t, ListDevicesDataEvent::src_infos_type&& src) -> void;

  private:
  // internal types
  U3_ADD_SUPER_CLASS (::libs::events_media::events::BaseDataEvent)

  src_names_type    source_dll_names_;   //< Идентификаторы групп устройств. Системно зависимое значение. Для примера значений: directshow, direct etc
  src_devinfos_type dnodes_devices_;     //< Список устройств для каждой группы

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

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_media::events::DataSourceInfo);
U3_BOOST_CLASS_EXPORT_KEY (::libs::events_media::events::ListDevicesDataEvent);
