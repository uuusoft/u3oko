#pragma once
/**
\file       enum-codec-modes.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::props::videos::generic::codec
{
/// Перечсиление режимов видеокодека
enum class CodecModes : std::uint32_t
{
  coder   = 0x00,   //< Режим кодера
  decoder = 0x01,   //< Режим декодер
  unknown = 0xFF    //< Не определенно для общности
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const CodecModes&) -> void;
auto tag_invoke (::boost::json::value_to_tag< CodecModes >, const ::boost::json::value&) -> CodecModes;
auto to_string (const CodecModes&) -> const std::string&;
}   // namespace libs::events_base::props::videos::generic::codec
