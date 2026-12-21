#pragma once
/**
\file       convert-json-helper-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       10.06.2022
*/

namespace libs::utility::json
{
auto get_bool (const ::boost::json::value& val) -> bool;
auto get_int32 (const ::boost::json::value& val) -> std::int32_t;
auto get_uint32 (const ::boost::json::value& val) -> std::uint32_t;
auto get_int64 (const ::boost::json::value& val) -> std::int64_t;
auto get_uint64 (const ::boost::json::value& val) -> std::uint64_t;
auto get_float (const ::boost::json::value& val) -> float;
auto get_double (const ::boost::json::value& val) -> double;
auto get_string (const ::boost::json::value& val) -> std::string;
auto to_string (const std::string& val) -> std::string;

template< class T >
auto
extract (
  const ::boost::json::object& obj,
  T&                           res,
  ::boost::string_view         key) -> void
{
  res = ::boost::json::value_to< T > (obj.at (key));
}

auto is_valid_json (std::string_view) -> bool;
}   // namespace libs::utility::json
