#pragma once
/**
\file       sys-info-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::utility::sys::os::win32
{
class SysInfoImpl final : public ISysInfo
{
  public:
  virtual ~SysInfoImpl ();

  auto get (const HardwareType&) const -> std::string override;
  auto count_cpu () const -> std::int16_t override;

  private:
  mutable cpu::CpuInfo helper_;   //<
};
}   // namespace libs::utility::sys::os::win32
