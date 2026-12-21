#pragma once
/**
\file       hsl2rgb-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::doptim::impl::algs
{
class CHSL2RgbAlg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.s16bit.convert.hsl_vs_rgb.hsl_to_rgb24";

  CHSL2RgbAlg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
