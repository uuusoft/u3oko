#pragma once
/**
\file       x16-x8-alg.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace services::doptim::impl::algs
{
class CX16_X8Alg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.x16_x8";

  CX16_X8Alg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
