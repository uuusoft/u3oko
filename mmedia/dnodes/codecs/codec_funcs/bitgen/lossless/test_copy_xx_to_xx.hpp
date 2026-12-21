#pragma once
/**
\file       test_copy_xx_to_xx.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace dnodes::codecs::bitgen::lossless::test_copy_xx_to_xx::consts
{
inline constexpr std::string_view id_string { "test_copy_xx_to_xx" };
inline constexpr std::uint32_t    src_short_granularity { 1 };
inline constexpr std::uint32_t    src_granularity { src_short_granularity };
inline constexpr std::uint32_t    dst_granularity { src_granularity };
}   // namespace dnodes::codecs::bitgen::lossless::test_copy_xx_to_xx::consts


namespace dnodes::codecs::bitgen::lossless::test_copy_xx_to_xx
{
class CObj : public IBitGen
{
  public:
  CObj ()          = default;
  virtual ~CObj () = default;

  protected:
  virtual auto
  forward_int (
    const void*         src,
    const std::uint32_t count_byte_src,
    void*               dst,
    std::uint32_t&      count_byte_dst) -> void override
  {
    count_byte_dst = count_byte_src;
    ::libs::utility::mem::mem_copy_raw (src, dst, count_byte_src);
  }

  virtual auto
  backward_int (
    const void*         src,
    const std::uint32_t count_byte_src,
    void*               dst,
    std::uint32_t&      count_byte_dst) -> void override
  {
    forward_int (src, count_byte_src, dst, count_byte_dst);
  }

  virtual auto
  get_granularity_int () const -> std::uint32_t override
  {
    return consts::src_granularity;
  }

  virtual auto
  get_id_int () const -> const std::string& override
  {
    return id_string_;
  }

  virtual auto
  get_max_size_int (const std::uint32_t src_size) const -> std::uint32_t override
  {
    return (src_size / get_granularity_int ()) * consts::dst_granularity;
  }

  private:
  const std::string id_string_ { consts::id_string };   //<
};
}   // namespace dnodes::codecs::bitgen::lossless::test_copy_xx_to_xx
