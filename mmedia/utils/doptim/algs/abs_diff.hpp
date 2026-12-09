#pragma once
/**
\file       abs_diff.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace utils::doptim::impl::algs
{
class CAbsDiffAlg final : public IOptimAlg
{
  public:
  inline static constexpr const char* val_key = "libs.optim.s16bit.ops.sub_abs_diff";

  CAbsDiffAlg ()
  {
    sync_impl (::libs::optim::io::TInit ());
    sel_.set_algoritm_name (val_key);
  }

  virtual ~CAbsDiffAlg () = default;

  protected:
  virtual auto
  sync_impl_int (const ::libs::optim::io::TInit& iinfo) -> void override
  {
    switch (iinfo.ext_)
    {
#ifdef U3_CPU_X86
    case ::libs::utility::sys::cpu::CpuExts::avx2:
      // sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_avx2);
      break;
    case ::libs::utility::sys::cpu::CpuExts::avx1:
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_avx1);
      break;
    case ::libs::utility::sys::cpu::CpuExts::sse4_2:
    case ::libs::utility::sys::cpu::CpuExts::sse4_1:
    case ::libs::utility::sys::cpu::CpuExts::sse3:
    case ::libs::utility::sys::cpu::CpuExts::sse2:
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_sse2);
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
      break;
#endif
    case ::libs::utility::sys::cpu::CpuExts::alu:
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
      break;
    case ::libs::utility::sys::cpu::CpuExts::usual:
#ifdef U3_CPU_X86
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_sse2);
#elif defined(U3_CPU_ARM)
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
#else
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
#endif
      break;
#ifdef U3_CPU_ARM
    case ::libs::utility::sys::cpu::CpuExts::neon:
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
      break;
#endif
    default:
      ::libs::utility::checks::mark ("failed");
      sel_.set (::libs::optim::s16bit::ops::sub_abs_diff_alu);
      break;
    }
  }
};
}   // namespace utils::doptim::impl::algs
