#pragma once
/**
\file       event-bufs-histogram.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::events_base::props::videos::generic::histogram::syn
{
using off_buf_type = ::services::dbufs::video::consts::offs::off_buf_type;

namespace offs = ::services::dbufs::video::consts::offs;
}   // namespace libs::events_base::props::videos::generic::histogram::syn

namespace libs::events_base::props::videos::generic::histogram
{
struct EventBufsHistogram final : public ::libs::events::buf::EventBufs {
  public:
  EventBufsHistogram () = default;

  explicit EventBufsHistogram (
    bool              = false,
    std::int32_t      = -1,
    syn::off_buf_type = syn::offs::invalid,
    syn::off_buf_type = syn::offs::invalid);

  explicit EventBufsHistogram (
    const ::libs::events::buf::EventBufs&,
    bool         = false,
    std::int32_t = -1);

  bool         norm_ { false };   //<
  std::int32_t dindx_ { -1 };     //<

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const EventBufsHistogram&) -> void;
auto tag_invoke (::boost::json::value_to_tag< EventBufsHistogram >, const ::boost::json::value& jvs) -> EventBufsHistogram;
}   // namespace libs::events_base::props::videos::generic::histogram

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::videos::generic::histogram::EventBufsHistogram);
