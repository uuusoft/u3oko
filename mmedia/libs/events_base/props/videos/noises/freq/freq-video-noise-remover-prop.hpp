#pragma once
/**
\file       freq-video-noise-remover-prop.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::events_base::props::videos::noises::freq
{
class FreqVideoNoiseRemoverProp final : virtual public events_base::Event
{
  friend class boost::serialization::access;

  protected:
  struct Acessor {
    explicit Acessor (int) {};
  };

  public:
  // ext types
  // using freq_bufs_type = std::list< std::pair< syn::persistent_off_buf_type, InfoBuffFreqNoiseRemover > >;
  using freq_bufs_type = std::vector< InfoBuffFreqNoiseRemover >;

  U3_ADD_POINTERS_TO_SELF (FreqVideoNoiseRemoverProp)
  U3_ADD_MAKE_SHARED_THIS (FreqVideoNoiseRemoverProp)
  U3_ADD_DELETE_MOVE_COPY (FreqVideoNoiseRemoverProp)

  explicit FreqVideoNoiseRemoverProp (const Acessor& = Acessor (0));
  virtual ~FreqVideoNoiseRemoverProp () = default;

  static constexpr auto
  gen_get_mid () -> const IEvent::hid_type&
  {
    static constexpr const char*            chret { "libs/events_base/props/videos/noises/freq/freq-video-noise-remover-prop" };
    static constexpr const IEvent::hid_type ret { chret };
    return ret;
  }

  freq_bufs_type bufs_;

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
}   // namespace libs::events_base::props::videos::noises::freq

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::videos::noises::freq::FreqVideoNoiseRemoverProp);
