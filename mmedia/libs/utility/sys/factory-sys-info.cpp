/**
\file       factory-sys-info.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../-utility-lib-includes-int.hpp"

namespace libs::utility::sys
{
auto
get_impl () -> ISysInfo::raw_ptr
{
#ifdef U3_OS_WIN32_DESKTOP
  static ISysInfo::ptr ret { std::make_shared< os::win32::SysInfoImpl > () };
#elifdef U3_OS_ANDROID
  static ISysInfo::ptr ret { std::make_shared< os::android::SysInfoImpl > () };
#elif defined(U3_OS_GNU_LINUX) || defined(U3_OS_RASPBERRY) || defined(U3_OS_ORANGE_PI)
  static ISysInfo::ptr ret { std::make_shared< os::linux::SysInfoImpl > () };
#elifdef U3_OS_MACX_DESKTOP
  static ISysInfo::ptr ret { std::make_shared< os::mac::SysInfoImpl > () };
#else
#  error select OS
#endif
  return ret.get ();
}
}   // namespace libs::utility::sys
