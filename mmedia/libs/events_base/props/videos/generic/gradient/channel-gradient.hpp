#pragma once
/**
\file       channel-gradient.hpp
\author     Erashov Anton erashov2026@proton.me
\date       28.05.2022
*/

namespace libs::events_base::props::videos::generic::gradient
{
struct ChannelGradient final {
  explicit ChannelGradient (const Gradients& type = Gradients::skip);
  virtual ~ChannelGradient () = default;

  Gradients                       gradient_type_ { Gradients::skip };   //<
  bool                            animation_ { false };                 //<
  bool                            blure_ { false };                     //<
  std::array< std::int16_t, 256 > vals_;                                //<
  std::string                     string_vals_;                         //<
  std::string                     future_ext_;                          //<

  private:
  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const ChannelGradient&) -> void;
auto tag_invoke (::boost::json::value_to_tag< ChannelGradient >, const ::boost::json::value&) -> ChannelGradient;
}   // namespace libs::events_base::props::videos::generic::gradient

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::videos::generic::gradient::ChannelGradient);
