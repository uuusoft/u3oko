#pragma once
/**
\file       uyvy2rgb-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       28.03.2026
*/

namespace services::doptim::impl::algs
{
class CUYVY2RgbAlg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.uyvy_rgb24";

  CUYVY2RgbAlg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
