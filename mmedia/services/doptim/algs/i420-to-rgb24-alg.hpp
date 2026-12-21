#pragma once
/**
\file       i420-to-rgb24-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::doptim::impl::algs
{
class I420ToRgb24Alg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.convert.i420_rgb24";

  I420ToRgb24Alg ()
  {
    sync_impl (::libs::optim::io::TInit ());

    sel_.set_algoritm_name (val_key);
    sel_.set_block_align_x (8);
    sel_.set_block_align_y (8);
  }

  protected:
  auto sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override;
};
}   // namespace services::doptim::impl::algs
