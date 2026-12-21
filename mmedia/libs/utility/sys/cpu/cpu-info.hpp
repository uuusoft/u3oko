#pragma once
/**
\file       cpu-info.hpp
\brief      Class for checking CPU
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2016
*/

namespace libs::utility::sys::cpu
{
class CpuInfo final
{
  public:
  CpuInfo ();

  CpuExts get_max () const;
  CpuExts get_min () const;

  auto is_less (const CpuExts&, const CpuExts&) const -> bool;
  auto full_text (std::string&) -> void;

  protected:
  SupportExtensionCPU         exts_;                   //<
  TextExtCpu                  texter_;                 //<
  std::vector< CpuExts >      ext_cpu_ranged_;         //<
  std::vector< CpuMinorExts > ext_minor_cpu_ranged_;   //<
  std::vector< DspExts >      ext_dsp_ranged_;         //<
  std::vector< CpuExts >      all_ext_;                //<
};
}   // namespace libs::utility::sys::cpu
