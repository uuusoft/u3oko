#pragma once
/**
\file       statistic-info.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace dnodes::codecs::codec_gen
{
struct StatisticInfo final {
  public:
  //  ext types
  using stages_type = boost::unordered_flat_map< std::string, StatisticStage, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> >;

  StatisticInfo ()  = default;
  ~StatisticInfo () = default;

  auto
  self_test () const -> bool
  {
    ::libs::utility::checks::throw_if (stages_.empty ());
    return !stages_.empty ();
  }

  auto
  update (const std::string& id, std::size_t val) -> void
  {
    stages_[id].update (val);
  }

  auto
  reset () -> void
  {
    stages_.clear ();
  }

  stages_type stages_;   //<
};
}   // namespace dnodes::codecs::codec_gen
