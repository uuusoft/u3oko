#pragma once
/**
\file       application-prop.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Объявление типа для хранения (в xml) свойств для приложения в целом
*/

namespace libs::events_base::props::application
{
/// Тип для хранения свойств, общих для приложения в целом
class ApplicationProp : virtual public events_base::Event
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (ApplicationProp)
  U3_ADD_MAKE_SHARED_THIS (ApplicationProp)
  U3_ADD_DELETE_MOVE_COPY (ApplicationProp)
  using xml_path_folders_type = std::vector< std::string >;

  explicit ApplicationProp (const Acessor& = Acessor (0));
  virtual ~ApplicationProp () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_base/props/application/application-prop" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  auto is_single_process () const -> bool;
  auto get_messenger_impl () const -> const std::string&;

  protected:
  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto load_json_int (const ::boost::json::object&) -> void override;
  auto save_json_int (::boost::json::object&) const -> void override;
  auto copy_int (const IEvent::craw_ptr) -> void override;

  private:
  U3_ADD_SUPER_CLASS (::libs::events_base::Event)

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  std::string                   machine_name_;                //< Имя машины для человека
  ::libs::utility::utils::cuuid machine_guid_id_;             //< Идентификатор машины (постоянный на все время инсталяции системы на данную машину, генерируется автоматически при инсталяции)
  bool                          single_process_ { true };     //< Флаг, режим работы в одной процессе, иначе в нескольких
  std::string                   messenger_impl_ { "fast" };   //< Текстовый идентфикатор реализации передачи сообщений (и данных) между подсистемами. Пустое значение - значение по умолчанию
};
}   // namespace libs::events_base::props::application

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::application::ApplicationProp);
