#pragma once
/**
\file       detect-violation.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/

namespace libs::events_base::runtime::video
{
/// Событие-уведомление о сработки детектора автивности (движение/звук/etc)
class DetectViolation : public RuntimeEvent
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (DetectViolation)
  U3_ADD_MAKE_SHARED_THIS (DetectViolation)
  U3_ADD_DELETE_MOVE_COPY (DetectViolation)

  explicit DetectViolation (const Acessor& = Acessor (0), const DetectViolations& = DetectViolations::start);
  virtual ~DetectViolation () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_base/runtime/video/detect-violation" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  auto sync_event_props (const DetectViolations&) -> void;
  auto set_state (const DetectViolations& state) -> void;
  auto get_state () const -> const DetectViolations&;

  protected:
  DetectViolations state_ { DetectViolations::start };   //< Признак того, что акивность стартовала (в противном случае это признак окончания активности)

  private:
  U3_ADD_SUPER_CLASS (::libs::events_base::runtime::RuntimeEvent)

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto copy_int (const IEvent::craw_ptr) -> void override;
};
}   // namespace libs::events_base::runtime::video

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::runtime::video::DetectViolation);
