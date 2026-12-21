#pragma once
/**
\file       sync-objs.hpp
\date       17.03.2026
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::runtime::control
{
/// Событие для синхронизации состояния объектов (камеры/микрофон/пр.) для клиента
class SyncObjs : public RuntimeEvent
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  inline constexpr static std::uint32_t max_group_count { 6 };   //< с учетом количество действия 4 достаточно для всех случаев синхронизации
  //  ext types
  using obj_id_type = std::string;
  using groups_type = std::array< SyncObjsGroup, max_group_count >;

  U3_ADD_POINTERS_TO_SELF (SyncObjs)
  U3_ADD_MAKE_SHARED_THIS (SyncObjs)
  U3_ADD_DELETE_MOVE_COPY (SyncObjs)

  explicit SyncObjs (const Acessor& = Acessor (0));
  explicit SyncObjs (const groups_type& groups);
  virtual ~SyncObjs () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_base/runtime/control/sync-objs" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  auto get_groups () const -> const groups_type&;
  auto update_groups () -> groups_type&;
  auto get_client_id () const -> const std::string&;
  auto update_client_id () -> std::string&;

  private:
  U3_ADD_SUPER_CLASS (::libs::events_base::runtime::RuntimeEvent)

  std::string client_id_;    //<
  groups_type obj_groups_;   //<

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
}   // namespace libs::events_base::runtime::control

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::runtime::control::SyncObjs);
