#pragma once
/**
\file       buf-video-convolution-prop.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::props::videos::generic::convolution::syn
{
using off_buf_type = ::services::dbufs::video::consts::offs::off_buf_type;
}

namespace libs::events_base::props::videos::generic::convolution
{
struct BuffVideoConvolutionProp final : public ::libs::events::buf::EventBufs {
  public:
  explicit BuffVideoConvolutionProp (
    const syn::off_buf_type = services::dbufs::video::consts::offs::invalid,
    const syn::off_buf_type = services::dbufs::video::consts::offs::invalid,
    const Convs&            = Convs::skip,
    const std::int32_t      = 5,
    const std::int32_t      = 0,
    const bool              = false);

  explicit BuffVideoConvolutionProp (
    const ::libs::events::buf::EventBufs&,
    const Convs&       = Convs::skip,
    const std::int32_t = 5,
    const std::int32_t = 0,
    const bool         = false);

  Convs                       convolution_type_ { Convs::skip };   //<
  std::int32_t                core_size_ { 5 };                    //<
  std::int32_t                core_koeff_ { 0 };                   //<
  bool                        use_module_ { false };               //<
  std::vector< std::int16_t > core_vals_;                          //<

  protected:
  auto check_int () -> void override;
  auto correct_int () -> void override;

  private:
  U3_ADD_SUPER_CLASS (::libs::events::buf::EventBufs)

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const BuffVideoConvolutionProp&) -> void;
auto tag_invoke (::boost::json::value_to_tag< BuffVideoConvolutionProp >, const ::boost::json::value&) -> BuffVideoConvolutionProp;
}   // namespace libs::events_base::props::videos::generic::convolution

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::videos::generic::convolution::BuffVideoConvolutionProp);
