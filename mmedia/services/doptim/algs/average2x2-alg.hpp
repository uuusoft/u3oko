#pragma once
/**
\file       average2x2-alg.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
// EAI-REMOVE old shit
namespace services::doptim::impl::algs
{
#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
class CAverage2x2Alg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key;

  CAverage2x2Alg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  virtual ~CAverage2x2Alg () = default;

  protected:
  auto
  sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override
  {
    switch (iinfo.ext_)
    {
#  if defined(U3_CPU_X86)
    case syn::CpuExts::avx2:
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_avx2);
      break;
    case syn::CpuExts::avx1:
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_avx1);
      break;
    case syn::CpuExts::sse4_2:
    case syn::CpuExts::sse4_1:
    // case syn::CpuExts::eecI64:
    case syn::CpuExts::sse3:
    case syn::CpuExts::sse2:
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_sse2);
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_alu);
      break;
#  endif
    case syn::CpuExts::alu:
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_alu);
      break;
    case syn::CpuExts::usual:
#  if defined(U3_CPU_X86)
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_sse2);
#  elif defined(U3_CPU_ARM)
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_alu);
#  else
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_alu);
#  endif
      break;
#  if defined(U3_CPU_ARM)
    case syn::CpuExts::neon:
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_alu);
      break;
#  endif
    default:
      ::libs::utility::checks::mark ("failed");
      sel_.set (::libs::optim::s16bit::filter::jam::aver1_2x2_alu);
      break;
    }
  }
};
#endif
}   // namespace services::doptim::impl::algs
