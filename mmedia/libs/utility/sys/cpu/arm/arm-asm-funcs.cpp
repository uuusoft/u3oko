/**
\file       arm-asm-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../../-utility-lib-includes-int.hpp"
#include "arm-asm-funcs.hpp"

#ifdef U3_CPU_ARM

namespace libs::utility::sys::cpu::arm
{
auto
get_text_about_cpu () -> std::string
{
  // debug
  std::string ret = "test text cpu arm";
  ::libs::utility::checks::throw_if (ret.empty ());
  return ret;
}


auto
get_exts_cpu (SupportExtensionCPU &ret) -> bool
{
  ret.set (CpuExts::neon);
  return true;
}


auto
get_all_info_cpu (SupportExtensionCPU &ret) -> bool
{
  ret.reset ();
  ::libs::utility::checks::test (get_exts_cpu (ret), "get_all_info_cpu");
  ret.id_cpu_ = get_text_about_cpu ();
  return true;
}
}   // namespace libs::utility::sys::cpu::arm

#endif
