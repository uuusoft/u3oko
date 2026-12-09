#pragma once
/**
\file   CVideoTextProp.hpp
\author   Erashov Anton erashov2026@proton.me
\date   01.01.2017
*/

// old shit
namespace libs::events_base::props::videos::generics::text
{
#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
class CVideoTextProp : virtual public events_base::Event
{
  friend class boost::serialization::access;

  public:
  U3_ADD_POINTERS_TO_SELF (CVideoTextProp)

  CVideoTextProp ();
  virtual ~CVideoTextProp () = default;

  bool enable_;

  protected:
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto copy_int (const IEvent::ptr&) -> void override;

  private:
  U3_ADD_SUPER_CLASS (events_base::Event)

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};
#endif
}   // namespace libs::events_base::props::videos::generics::text

// U3_BOOST_CLASS_EXPORT_KEY( ::libs::events_base::props::videos::generic::text::CVideoTextProp );
