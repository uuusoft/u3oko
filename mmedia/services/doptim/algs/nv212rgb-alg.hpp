#pragma once
/**
\file       nv212rgb-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::doptim::impl::algs
{
class CNV212RgbAlg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.nv21_rgb24";

  CNV212RgbAlg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
