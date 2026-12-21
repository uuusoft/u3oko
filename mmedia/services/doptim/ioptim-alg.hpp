#pragma once
/**
\file       ioptim-alg.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

// EAI-REFACT
namespace services::doptim::impl::syn
{
using hioptim = ::libs::optim::io::hioptim;
}

namespace services::doptim::impl
{
class IOptimAlg
{
  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (IOptimAlg)

  IOptimAlg ()          = default;
  virtual ~IOptimAlg () = default;

  auto
  get () -> syn::hioptim
  {
    ::libs::utility::checks::throw_if (false == sel_.self_test ());
    return sel_;
  }

  auto
  sync_impl (const ::libs::optim::io::TInit& iinfo) -> void
  {
    try
    {
      sync_impl_int (iinfo);
    }
    catch (const std::exception& excpt)
    {
      U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
    }
    catch (...)
    {
      U3_LOG_DATA_EXCEPT ("what:...");
    }
  }

  protected:
  //  IOptimAlg interface
  virtual auto sync_impl_int (const ::libs::optim::io::TInit&) -> void = 0;

  syn::hioptim::func_type func_;             //<
  syn::hioptim            sel_ { &func_ };   //<
};
}   // namespace services::doptim::impl
