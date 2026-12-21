#pragma once
/**
\file       enum-scalers.hpp
\author     Erashov Anton erashov2026@proton.me
\date       18.06.2022
*/

namespace libs::events_base::props::videos::generic::scaler
{
enum class Scalers : std::uint32_t
{
  nearest     = 0x00,   //<
  bilinear    = 0x01,   //<
  fixed_pow2  = 0x02,   //<
  simple_copy = 0x03,   //<
  unknown     = 0xFF    //<
};

auto str2scaler_type (const std::string&) -> Scalers;
auto to_string (const Scalers&) -> std::string;
auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const Scalers&) -> void;
auto tag_invoke (::boost::json::value_to_tag< Scalers >, const ::boost::json::value&) -> Scalers;
}   // namespace libs::events_base::props::videos::generic::scaler
