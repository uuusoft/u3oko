#pragma once
/**
\file       statistic-stage.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::codecs::codec_gen
{
struct StatisticStage final {
  public:
  StatisticStage ()  = default;
  ~StatisticStage () = default;

  auto
  self_test () const -> bool
  {
    return true;
  }

  auto
  update (std::uint64_t val) -> void
  {
    ::libs::utility::checks::throw_if (val <= 0);
    size_datas_[0] = std::min< std::uint64_t > (size_datas_[0], val);
    size_datas_[1] = std::max< std::uint64_t > (size_datas_[1], val);
    size_datas_[2] += val;
  }

  std::array< std::uint64_t, 3 > size_datas_ { 0xFFFFFFFFFFFFFFFFull, 0, 0 };   //< min, max, sum
};
}   // namespace dnodes::codecs::codec_gen
