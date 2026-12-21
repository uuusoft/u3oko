#pragma once
/**
\file       vec2image-prop.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::events_base::props::videos::generic::vec2image
{
class Vec2ImageProp final : public ::libs::events_base::Event
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  //  ext types
  using vec_bufs_type = std::vector< EventBufsVec2Image1 >;

  U3_ADD_POINTERS_TO_SELF (Vec2ImageProp)
  U3_ADD_MAKE_SHARED_THIS (Vec2ImageProp)
  U3_ADD_DELETE_MOVE_COPY (Vec2ImageProp)

  explicit Vec2ImageProp (
    const Acessor& = Acessor (0),
    vec_bufs_type  = { EventBufsVec2Image1 (::services::dbufs::video::consts::offs::temp1, ::services::dbufs::video::consts::offs::lit) });

  virtual ~Vec2ImageProp () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_base/props/videos/generic/vec2image/vec2image-prop" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  vec_bufs_type bufs_;

  private:
  U3_ADD_SUPER_CLASS (::libs::events_base::Event)

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  // IEvent overrides
  auto get_mid_int () const -> const ::libs::events::IEvent::hid_type& override;
  auto clone_int (const ::libs::events::Deeps&) const -> ::libs::events::IEvent::ptr override;
  auto load_json_int (const ::boost::json::object&) -> void override;
  auto save_json_int (::boost::json::object&) const -> void override;
  auto copy_int (const IEvent::craw_ptr) -> void override;
};
}   // namespace libs::events_base::props::videos::generic::vec2image

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::videos::generic::vec2image::Vec2ImageProp);
