#pragma once
/**
\file       info-log-session.hpp
\author     Erashov Anton erashov2026@proton.me
\date       24.05.2022
*/

namespace libs::events_log::events
{
struct InfoLogSession final {
  // ext types
  using id_session_type = std::string;

  explicit InfoLogSession (
    id_session_type = "",
    std::uint64_t   = 0);

  virtual ~InfoLogSession () = default;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;

  id_session_type session_id_;                //<
  std::uint64_t   size_session_data_ { 0 };   //<
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const InfoLogSession&) -> void;
auto tag_invoke (::boost::json::value_to_tag< InfoLogSession >, const ::boost::json::value&) -> InfoLogSession;
}   // namespace libs::events_log::events

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_log::events::InfoLogSession);
