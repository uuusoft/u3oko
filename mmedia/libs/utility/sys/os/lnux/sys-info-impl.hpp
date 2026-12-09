#pragma once
/**
\file       sys-info-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#if defined(U3_OS_GNU_LINUX) || defined(U3_OS_RASPBERRY) || defined(U3_OS_ORANGE_PI)

namespace libs::utility::sys::os::linux
{
class SysInfoImpl : public ::libs::utility::sys::ISysInfo
{
  public:
  virtual ~SysInfoImpl ();

  auto get (const HardwareType&) const -> std::string override;
  auto count_cpu () const -> std::int16_t override;

  private:
  mutable cpu::CpuInfo helper_;   //< ???
};
}   // namespace libs::utility::sys::os::linux

#endif
