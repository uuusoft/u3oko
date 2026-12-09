#pragma once
/**
\file       base-id-prop.hpp
\author     Erashov Anton erashov2026@proton.me
\date       18.07.2018
*/

namespace libs::events_base::props::base_id
{
/// Свойства фильтра графа обработк данных для идентификации объекта данных.
class BaseIdProp final : virtual public events_base::Event
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  // ext types
  using buf_infos_type = std::list< Buff2ModuleInfo >;

  U3_ADD_POINTERS_TO_SELF (BaseIdProp)
  U3_ADD_MAKE_SHARED_THIS (BaseIdProp)
  U3_ADD_DELETE_MOVE_COPY (BaseIdProp)

  explicit BaseIdProp (const Acessor& = Acessor (0));
  virtual ~BaseIdProp () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_base/props/base_id/base-id-prop" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  source_name_type source_name_;   //< Имя источника-объекта (камеры, микрофон etc)
  buf_infos_type   buf2modules_;   //< Информация о маршрутизации данных от этого источника

  protected:
  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto load_json_int (const ::boost::json::object&) -> void override;
  auto save_json_int (::boost::json::object&) const -> void override;
  auto copy_int (const IEvent::craw_ptr) -> void override;

  private:
  //  internal typess
  U3_ADD_SUPER_CLASS (::libs::events_base::Event)

  void load_buf2module (const ::pugi::xml_named_node_iterator& node, Buff2ModuleInfo* prop);

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};
}   // namespace libs::events_base::props::base_id

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::base_id::BaseIdProp);
