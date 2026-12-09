#pragma once
/**
\file       empty.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::codecs::bitgen::lossy::pack_64s_to_70b_1::consts
{
inline constexpr std::string_view id_string { "pack_64s_to_70b_1" };
inline constexpr std::uint32_t    src_short_granularity { 64 };
inline constexpr std::uint32_t    src_granularity { sizeof (std::int16_t) * src_short_granularity };
inline constexpr std::uint32_t    dst_granularity { sizeof (std::uint8_t) * 68 };
}   // namespace dnodes::codecs::bitgen::lossy::pack_64s_to_70b_1::consts


namespace dnodes::codecs::bitgen::lossy::pack_64s_to_70b_1
{
class CObj : public IBitGen
{
  public:
  CObj ()          = default;
  virtual ~CObj () = default;

  protected:
  //  IBitGen overrides
  void forward_int (const void*, const std::uint32_t, void*, std::uint32_t&) override;
  void backward_int (const void*, const std::uint32_t, void*, std::uint32_t&) override;
  // auto forward_int (const void*, const std::uint32_t, void*, std::uint32_t&) -> void override;
  // auto backward_int (const void*, const std::uint32_t, void*, std::uint32_t&) -> void override;
  auto get_granularity_int () const -> std::uint32_t override;
  auto get_id_int () const -> const std::string& override;
  auto get_max_size_int (const std::uint32_t) const -> std::uint32_t override;

  private:
  const std::string id_string_ { consts::id_string };   //<
};
}   // namespace dnodes::codecs::bitgen::lossy::pack_64s_to_70b_1
