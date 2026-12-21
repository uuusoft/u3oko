#pragma once
/**
\file       ycb2rgb24-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       30.07.2018
*/

namespace services::doptim::impl::algs
{
class YCB2RgbAlg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.ycb_rgb24";

  YCB2RgbAlg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
