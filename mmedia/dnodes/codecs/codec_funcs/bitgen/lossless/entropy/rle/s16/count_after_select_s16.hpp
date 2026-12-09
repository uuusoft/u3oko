#pragma once
/**
\file       count_after_select_u8.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace dnodes::codecs::bitgen::lossless::entropy::rle::s16::consts
{
inline constexpr std::string_view id_string { "rle_after_select_s16" };
inline constexpr std::uint32_t    src_short_granularity { sizeof (std::int16_t) };
inline constexpr std::uint32_t    src_granularity { src_short_granularity };
inline constexpr std::uint32_t    dst_granularity { src_granularity };
}   // namespace dnodes::codecs::bitgen::lossless::entropy::rle::s16::consts


namespace dnodes::codecs::bitgen::lossless::entropy::rle::s16
{
class CObj : public IBitGen
{
  public:
  //  ext types
  typedef CGenericObj< std::uint16_t > impl_type;

  CObj ()          = default;
  virtual ~CObj () = default;

  protected:
  auto forward_int (const void*, const std::uint32_t, void*, std::uint32_t&) -> void override;
  auto backward_int (const void*, const std::uint32_t, void*, std::uint32_t&) -> void override;
  auto get_granularity_int () const -> std::uint32_t override;
  auto get_id_int () const -> const std::string& override;
  auto get_max_size_int (const std::uint32_t) const -> std::uint32_t override;

  private:
  const std::string id_string_ { consts::id_string };   //<
  impl_type         impl_;                              //<
};
}   // namespace dnodes::codecs::bitgen::lossless::entropy::rle::s16
