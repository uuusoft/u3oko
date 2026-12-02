/**
\file       sys-info-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../../-utility-lib-includes-int.hpp"
#include "sys-info-impl.hpp"

#ifdef U3_OS_WIN32_DESKTOP

namespace libs::utility::sys::os::win32
{
inline std::string
get_os_info ()
{
  std::string    ret;
  OSVERSIONINFOA info;

  memset (&info, 0, sizeof (info));

  info.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);

  if (!GetVersionExA (&info))
  {
    ::libs::utility::checks::mark ("failed");
    ret = "GetVersionEx failed";
    ret += ::libs::utility::consts::new_line;
    return ret;
  }

  ret = "OS ";
  ret += std::to_string (info.dwMajorVersion);
  ret += ".";
  ret += std::to_string (info.dwMinorVersion);
  ret += " ";
  ret += info.szCSDVersion;
  ret += ".";
  ret += ::libs::utility::consts::new_line;

  return ret;
}


inline std::string
get_mem_info ()
{
  std::string        ret;
  const std::int32_t b2mb = 1024 * 1024;
  MEMORYSTATUSEX     info;

  memset (&info, 0, sizeof (info));
  info.dwLength = sizeof (info);

  if (!GlobalMemoryStatusEx (&info))
  {
    ::libs::utility::checks::mark ("failed");
    ret = "GlobalMemoryStatusEx failed";
    ret += ::libs::utility::consts::new_line;
    return ret;
  }

  ret += "Mem load ";
  ret += std::to_string (info.dwMemoryLoad);
  ret += ", ";
  ret += std::to_string (info.ullAvailPhys / b2mb);
  ret += "/";
  ret += std::to_string (info.ullTotalPhys / b2mb);
  ret += ", ";
  ret += std::to_string (info.ullAvailPageFile / b2mb);
  ret += "/";
  ret += std::to_string (info.ullTotalPageFile / b2mb);
  ret += "." + ::libs::utility::consts::new_line;

  return ret;
}


inline std::string
get_display_info ()
{
  std::string ret;

  ret += "Display, ";
  ret += std::to_string (GetSystemMetrics (SM_CMONITORS));
  ret += ", ";
  ret += std::to_string (GetSystemMetrics (SM_CXFULLSCREEN));
  ret += "x";
  ret += std::to_string (GetSystemMetrics (SM_CYFULLSCREEN));
  ret += ", ";
  ret += std::to_string (GetSystemMetrics (SM_CXSCREEN));
  ret += "x";
  ret += std::to_string (GetSystemMetrics (SM_CYSCREEN));
  ret += ", ";
  ret += std::to_string (GetSystemMetrics (SM_CXVIRTUALSCREEN));
  ret += "x";
  ret += std::to_string (GetSystemMetrics (SM_CYVIRTUALSCREEN));

  HWND    hwnd = GetDesktopWindow ();
  HBITMAP hbmp = 0;

  if (!hwnd)
  {
    ::libs::utility::checks::mark ("failed");
    ret += ".";
    ret += ::libs::utility::consts::new_line;
    return ret;
  }

  HDC hdc = GetDC (hwnd);

  if (!hdc)
  {
    ::libs::utility::checks::mark ("failed");
    ret += ".";
    ret += ::libs::utility::consts::new_line;
    return ret;
  }

  const std::int32_t func_ids[] = {
    BITSPIXEL,
    SHADEBLENDCAPS,
    RASTERCAPS,
    CURVECAPS,
    LINECAPS,
    POLYGONALCAPS,
    TEXTCAPS,
    COLORMGMTCAPS
  };

  std::array< int, 12 > funcs;

  for (std::size_t indx1 = 0; indx1 < std::size (func_ids); ++indx1)
  {
    funcs[indx1] = GetDeviceCaps (hdc, func_ids[indx1]);
  }

  hbmp = ::libs::utility::casts::static_cast_helper< HBITMAP > (GetCurrentObject (hdc, OBJ_BITMAP));

  if (hbmp)
  {
    ret += ", bits ";
    ret += std::to_string (funcs[0]);
    ret += ", shade ";
    ret += std::to_string (funcs[1]);
    ret += ", raster ";
    ret += std::to_string (funcs[2]);
    ret += ", curve ";
    ret += std::to_string (funcs[3]);
    ret += ", line ";
    ret += std::to_string (funcs[4]);
    ret += ", polygon ";
    ret += std::to_string (funcs[5]);
    ret += ", text ";
    ret += std::to_string (funcs[6]);
    ret += ", color ";
    ret += std::to_string (funcs[7]);
    ret += ".";
  }

  ret += ::libs::utility::consts::new_line;
  ::libs::utility::checks::throw_ifn (ReleaseDC (hwnd, hdc), "release dc");
  return ret;
}


SysInfoImpl::~SysInfoImpl ()
{
}


std::string
SysInfoImpl::get (const HardwareType& type) const
{
  std::string ret ("???");

  switch (type)
  {
  case HardwareType::os:
    ret = get_os_info ();
    break;
  case HardwareType::memory:
    ret = get_mem_info ();
    break;
  case HardwareType::display:
    ret = get_display_info ();
    break;
  case HardwareType::cpu:
    helper_.full_text (ret);
    break;
#  ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
  case HardwareType::cpu_speed:
    // ret = helpers::sys::cpu::x86::get_speed();
    ret = "???";
    break;
#  endif
  default:
    ::libs::utility::checks::throw_exception ("failed");
    break;
  }
  return ret;
}


std::int16_t
SysInfoImpl::count_cpu () const
{
  std::int16_t ret = 0;

  do
  {
    DWORD_PTR process_mask = 0;
    DWORD_PTR system_mask  = 0;

    if (!GetProcessAffinityMask (GetCurrentProcess (), &process_mask, &system_mask))
    {
      ret = 1;
      break;
    }

    for (std::size_t indx_bit = 0; indx_bit < sizeof (system_mask) * 8; ++indx_bit)
    {
      if (system_mask & 0x1)
      {
        ret++;
      }

      system_mask >>= 1;
    }

#  if 1

#  elif defined(MAC_OSX)
    int    mib[2];
    int    maxproc = 0;
    size_t len     = 0;

    mib[0] = CTL_KERN;
    mib[1] = KERN_MAXPROC;
    len    = sizeof (maxproc);
    sysctl (mib, 2, &maxproc, &len, 0, 0);

    ret += len;
#  else
    cpu_set_t cpu_info;
    int       ResFunct = sched_getaffinity (getpid (), sizeof (cpu_info), &cpu_info);
    for (uint32_t indx_cpu = 0; indx_cpu < sizeof (cpu_info); ++indx_cpu)
    {
      ret += CPU_ISSET (indx_cpu, &cpu_info);
    }
#  endif
  } while (false);

  return ret;
}
}   // namespace libs::utility::sys::os::win32

#endif
