#pragma once
/**
\file       sys-info-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#ifdef U3_OS_ANDROID

namespace libs::utility::sys::os::android
{
class SysInfoImpl : public ::libs::utility::sys::ISysInfo
{
  public:
  virtual ~SysInfoImpl ();

  auto get (const HardwareType&) const -> std::string override;
  auto count_cpu () const -> std::int16_t override;

  private:
  mutable cpu::CpuInfo helper_;
};
}   // namespace libs::utility::sys::os::android

#endif
