#pragma once
/**
\file       support-extension-cpu.hpp
\brief      возращает описание типа процессора через инструкцию cpuid
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/

namespace libs::utility::sys::cpu
{
struct SupportExtensionCPU final {
  SupportExtensionCPU ()  = default;
  ~SupportExtensionCPU () = default;

  auto
  reset () -> void
  {
    id_cpu_.clear ();
    exts_cpu_.clear ();
    minor_exts_cpu_.clear ();
  }

  auto
  check (const CpuExts& prop) const -> bool
  {
    return exts_cpu_.end () == exts_cpu_.find (prop) ? false : true;
  }

  auto
  check (const CpuMinorExts& prop) const -> bool
  {
    return minor_exts_cpu_.end () == minor_exts_cpu_.find (prop) ? false : true;
  }

  auto
  set (const CpuExts& prop) -> void
  {
    exts_cpu_.insert (prop);
  }

  auto
  set (const CpuMinorExts& prop) -> void
  {
    minor_exts_cpu_.insert (prop);
  }

  auto
  clear (const CpuExts& prop) -> void
  {
    exts_cpu_.erase (prop);
  }

  auto
  clear (const CpuMinorExts& prop) -> void
  {
    minor_exts_cpu_.erase (prop);
  }

  std::string                               id_cpu_;           //<
  boost::unordered_flat_set< CpuExts >      exts_cpu_;         //<
  boost::unordered_flat_set< CpuMinorExts > minor_exts_cpu_;   //<
};
}   // namespace libs::utility::sys::cpu
