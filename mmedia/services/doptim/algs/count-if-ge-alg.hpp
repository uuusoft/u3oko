#pragma once
/**
\file       count-if-ge-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/

namespace services::doptim::impl::algs
{
class CCountIfGEAlg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.s16bit.statistics.count_if_ge";

  CCountIfGEAlg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
