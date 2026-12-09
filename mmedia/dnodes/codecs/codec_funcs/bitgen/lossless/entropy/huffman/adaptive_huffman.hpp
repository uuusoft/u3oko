#pragma once
/**
\file       adaptive_huffman.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace dnodes::codecs::bitgen::lossless::entropy::huffman::consts
{
inline constexpr std::string_view id_string { "adaptive_huffman" };
inline constexpr std::uint32_t    src_short_granularity { 1 };
inline constexpr std::uint32_t    src_granularity { src_short_granularity };
inline constexpr std::uint32_t    dst_granularity { src_granularity };
}   // namespace dnodes::codecs::bitgen::lossless::entropy::huffman::consts

namespace dnodes::codecs::bitgen::lossless::entropy::huffman
{
class CObj : public IBitGen
{
  public:
  CObj ()          = default;
  virtual ~CObj () = default;

  protected:
  auto forward_int (const void*, const std::uint32_t, void*, std::uint32_t&) -> void override;
  auto backward_int (const void*, const std::uint32_t, void*, std::uint32_t&) -> void override;
  auto get_granularity_int () const -> std::uint32_t override;
  auto get_id_int () const -> const std::string& override;
  auto get_max_size_int (const std::uint32_t) const -> std::uint32_t override;

  private:
  const std::string  id_string_ { huffman::consts::id_string };   //<
  const std::uint8_t key_symbol_ { 0 };                           //<
};
}   // namespace dnodes::codecs::bitgen::lossless::entropy::huffman
