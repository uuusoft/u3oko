#pragma once
/**
\file       skip-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       26.12.2026
*/

namespace services::doptim::impl::algs
{
class SkipAlg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.s16bit.skip";

  SkipAlg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  protected:
  auto
  sync_impl_int (const ::libs::optim::io::TInit&) -> void override
  {
  }
};
}   // namespace services::doptim::impl::algs
