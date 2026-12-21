#pragma once
/**
\file       conv-mod-11x11-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::doptim::impl::algs
{
class CConvMod11x11Alg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.s16bit.conv.base.c11x11.mod";

  CConvMod11x11Alg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
