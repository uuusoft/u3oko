#pragma once
/**
\file       ievent.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::devents::impl
{
//  forward
class EventsImpl;
}   // namespace services::devents::impl

namespace libs::events
{
/// Базовый класс (интерфейс) всех событий системы
/// Под "событиями" подразумевается сохраняемые свойства фильтров, собственно события графа обработки данных, объекты обмена между модулями и прочее
class IEvent
{
  friend class boost::serialization::access;

  protected:
  struct Acessor;

  public:
  //  ext types
  using hid_type            = std::string_view;
  using persistent_hid_type = std::string;

  U3_ADD_POINTERS_TO_SELF (IEvent)
  U3_ADD_DELETE_MOVE_COPY (IEvent)

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events/ievent" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  virtual ~IEvent () = default;

  auto
  sync_event_props () -> void
  {
    // empty ok
  }

  auto get_mid () const -> const IEvent::hid_type&;
  /// Виртуальное копирование объекта через указатель на базовый класс
  /// \param[in]  src  указатель на объект-источник, должен быть того же типа, что и назначение
  auto copy (const IEvent::craw_ptr) -> void;
  /// Функция загрузки объекта из json
  /// \param[in]  prop узел
  auto load_json (const std::string&) -> void;
  /// Функция загрузки объекта из json
  /// \param[in]  prop узел
  auto save_json () const -> std::string;
  /// Функция возращает состояние объекта класса, с точки зрения возможности использования его свойств на данный момент
  /// \return   состояние события
  auto get_using_state () const -> const PropertyUsings&;
  /// Вспомогательная функция для синронизации текстового поля и значения используемого расширения CPU
  /// Нужна для работы с HTTP сервером, который работает только с текстовым полем
  auto sync_txt2val () -> void;
  /// Вспомогательная функция для синронизации текстового поля и значения используемого расширения CPU
  /// Нужна для работы с HTTP сервером, который работает только с текстовым полем
  auto sync_val2txt () -> void;
  /// Корректировка внутренних переменных структуры
  auto self_correct () -> void;
  ///
  auto
  is_failed () const -> bool
  {
    return is_failed_int ();
  }
  /// Функция клонирования объекта
  /// \param[in]  deep параметр задает глубину копирования (полное/только создание объекта по умолчанию)
  /// \return     копия объекта
  auto clone (const ::libs::events::Deeps& = Deeps::full) const -> IEvent::ptr;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  IEvent ();

  //  IEvent interface
  virtual auto get_mid_int () const -> const IEvent::hid_type&               = 0;
  virtual auto clone_int (const ::libs::events::Deeps&) const -> IEvent::ptr = 0;
  virtual auto load_json_int (const ::boost::json::object&) -> void          = 0;
  virtual auto save_json_int (::boost::json::object&) const -> void          = 0;
  virtual auto copy_int (const IEvent::craw_ptr) -> void;
  virtual auto self_correct_int () -> void;
  virtual auto sync_txt2val_int () -> void;
  virtual auto sync_val2txt_int () -> void;
  virtual auto is_failed_int () const -> bool;

  PropertyUsings state_ { PropertyUsings::disabled };   //< Общее состояние свойства (события) [отключено, включено и прочее]

  private:
  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

/// Вспомогательная функция для облегчения реализации клонирования в производных типах
/// \tparam     EventType тип события для которого будет реализовано клонирование
/// \param[in]  src      источник данных для клонирования
/// \param[in]  deep     глубина клонирования (только тип или еще и данные в нем)
/// \return     копия события
template< typename EventType >
auto
deep_clone (
  typename EventType::craw_ptr src,
  const Deeps&                 deep) -> IEvent::ptr
{
  auto res { EventType::make_shared_this () };   //  статическое создание типа.
  if (Deeps::full == deep)
  {
    res->copy (src);   //  виртуальное копирование.
  }
  return res;
}
}   // namespace libs::events

#if (U3_ENABLED_BOOST_SERIALIZTION)
U3_BOOST_CLASS_EXPORT_KEY (::libs::events::IEvent);
U3_BOOST_CLASS_TRACKING (::libs::events::IEvent, boost::serialization::track_always);
#endif
