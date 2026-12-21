#pragma once
/**
\file       yuy22rgb-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/

namespace services::doptim::impl::algs
{
class CYUY22RgbAlg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.yuy2_rgb24";

  CYUY22RgbAlg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
