#pragma once
/**
\file       base-interf-event.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/

namespace libs::events_base::runtime::interf
{
class BaseInterfEvent : public RuntimeEvent
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (BaseInterfEvent)
  U3_ADD_MAKE_SHARED_THIS (BaseInterfEvent)
  U3_ADD_DELETE_MOVE_COPY (BaseInterfEvent)

  explicit BaseInterfEvent (const Acessor& = Acessor (0));
  virtual ~BaseInterfEvent () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_base/runtime/interf/base-interf-event" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  auto set_active (bool enable) -> void;
  auto is_active () const -> bool;
  auto set_available (bool enable) -> void;
  auto is_available () const -> bool;

  protected:
  //  events_base::Event overrides
  auto copy_int (const IEvent::craw_ptr) -> void override;

  private:
  //  internal typess
  U3_ADD_SUPER_CLASS (RuntimeEvent)

  bool active_ { false };      //<
  bool available_ { false };   //<

  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
};
}   // namespace libs::events_base::runtime::interf

#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::runtime::interf::BaseInterfEvent);
#endif
