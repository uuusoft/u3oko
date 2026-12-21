#pragma once
/**
\file       rgb32-rgb24-alg.hpp
\date       22.02.2026
\author     Erashov Anton erashov2026@proton.me
*/

namespace services::doptim::impl::algs
{
class CRGB32_RGB24Alg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.rgb32_rgb24";

  CRGB32_RGB24Alg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
