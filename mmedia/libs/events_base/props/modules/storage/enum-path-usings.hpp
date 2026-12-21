#pragma once
/**
\file       enum-path-usings.hpp
\date       22.07.2018
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::props::modules::storage
{
enum class PathUsings : std::uint32_t
{
  disabled   = 0x00,   //<
  read_only  = 0x01,   //<
  write_only = 0x02,   //<
  read_write = 0x03,   //<
  unknown    = 0xFF    //<
};

auto str2using_path (const std::string&) -> PathUsings;
auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const PathUsings&) -> void;
auto tag_invoke (::boost::json::value_to_tag< PathUsings >, const ::boost::json::value&) -> PathUsings;
}   // namespace libs::events_base::props::modules::storage
