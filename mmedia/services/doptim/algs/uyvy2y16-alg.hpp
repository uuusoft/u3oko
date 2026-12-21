#pragma once
/**
\file       uyvy2y16-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       28.03.2026
*/

namespace services::doptim::impl::algs
{
class CUYVY2Y16Alg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.uyvy_y16";

  CUYVY2Y16Alg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
