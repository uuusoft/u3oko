#pragma once
/**
\file       x8-x16-alg.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace services::doptim::impl::algs
{
class CX8_X16Alg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.x8_x16";

  CX8_X16Alg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
