#pragma once
/**
\file       rgb2l2-alg.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace services::doptim::impl::algs
{
class CRgb2LAlg2 final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.s16bit.convert.l_vs_rgb2.rgb24_to_l";

  CRgb2LAlg2 ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
