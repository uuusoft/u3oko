#pragma once
/**
\file       mem-block-event.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::events_gui::events
{
//  forward
class CBuffHelper_ResetVideo;

class MemBlockEvent : public BaseGUIEvent
{
  friend class CBuffHelper_ResetVideo;
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (MemBlockEvent)
  U3_ADD_MAKE_SHARED_THIS (MemBlockEvent)
  U3_ADD_DELETE_MOVE_COPY (MemBlockEvent)

  explicit MemBlockEvent (
    const Acessor&                          = Acessor (0),
    const ::libs::link::mem::IBlockFakeMem& = ::libs::link::mem::IBlockFakeMem (),
    std::int32_t                            = 0);

  virtual ~MemBlockEvent ();

  TypeEvents get_type () const override;

  auto get_hmem () -> ::libs::link::mem::IBlockFakeMem;
  auto set_hmem (const ::libs::link::mem::IBlockFakeMem&) -> void;
  auto reset_video (void*) const -> bool;
  auto get_id () const -> std::int32_t;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_gui/events/props/mem-block-event" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  private:
  U3_ADD_SUPER_CLASS (::libs::events_gui::events::BaseGUIEvent)

  ::libs::link::mem::IBlockFakeMem hmem_;       //<
  std::int32_t                     id_ { 0 };   //<

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto copy_int (const IEvent::craw_ptr) -> void override;
};


class CBuffHelper_ResetVideo : public ::libs::link::mem::IHandlerMem
{
  public:
  CBuffHelper_ResetVideo (MemBlockEvent* obj) :
    obj_ (obj)
  {
  }

  virtual ~CBuffHelper_ResetVideo () = default;

  virtual bool
  update (void* pmem) const override
  {
    obj_->reset_video (pmem);
    return true;
  }

  private:
  mutable MemBlockEvent* obj_ { nullptr };   //<
};
}   // namespace libs::events_gui::events

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_gui::events::MemBlockEvent);
