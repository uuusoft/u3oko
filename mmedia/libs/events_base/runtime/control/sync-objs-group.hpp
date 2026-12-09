#pragma once
/**
\file       sync-objs-group.hpp
\date       17.03.2026
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::runtime::control
{
struct SyncObjsGroup {
  using time_point_type = std::chrono::system_clock::time_point;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  SyncTimes   time_ { SyncTimes::realtime };    //<
  SyncActions action_ { SyncActions::empty };   //<
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const SyncObjsGroup&) -> void;
auto tag_invoke (::boost::json::value_to_tag< SyncObjsGroup >, const ::boost::json::value&) -> SyncObjsGroup;
}   // namespace libs::events_base::runtime::control

U3_BOOST_CLASS_EXPORT_KEY (libs::events_base::runtime::control::SyncObjsGroup);
