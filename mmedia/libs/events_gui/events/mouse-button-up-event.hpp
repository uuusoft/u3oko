#pragma once
/**
\file       mouse-button-up-event.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::events_gui::events
{
class MouseButtonUpEvent : public BaseGUIEvent
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (MouseButtonUpEvent)
  U3_ADD_MAKE_SHARED_THIS (MouseButtonUpEvent)
  U3_ADD_DELETE_MOVE_COPY (MouseButtonUpEvent)

  explicit MouseButtonUpEvent (
    const Acessor&         = Acessor (0),
    const TypeMouseButton& = TypeMouseButton (),
    utils::IPos::ptr       = utils::IPos::ptr ());

  virtual ~MouseButtonUpEvent ();

  auto get_type () const -> TypeEvents override;

  auto get_type_button () const -> TypeMouseButton;
  auto set_type_button (const TypeMouseButton&) -> void;
  auto get_pos () const -> utils::IPos::ptr;
  auto set_pos (const utils::IPos::ptr&) -> void;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_gui/events/props/mouse-button-up-event" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  private:
  U3_ADD_SUPER_CLASS (::libs::events_gui::events::BaseGUIEvent)

  TypeMouseButton  type_;   //<
  utils::IPos::ptr pos_;    //<

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto copy_int (const IEvent::craw_ptr) -> void override;
};
}   // namespace libs::events_gui::events

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_gui::events::MouseButtonUpEvent);
