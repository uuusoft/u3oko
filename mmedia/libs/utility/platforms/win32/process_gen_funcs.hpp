#pragma once
/**
\file       process_gen_funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       07.11.2016
\brief      Функции для работы с процессами в win32
*/

namespace libs::utility::platforms::win32
{
inline auto
add_process_privilage () -> void
{
  HANDLE htk { 0 };
  ::libs::utility::checks::throw_if (0 == OpenProcessToken (GetCurrentProcess (), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &htk), "open process token");
  ::libs::utility::checks::throw_if (0 == htk);

  bool         res { true };
  const TCHAR* text_ids[] {
    SE_DEBUG_NAME,
    SE_LOCK_MEMORY_NAME,
    SE_INC_BASE_PRIORITY_NAME,
    SE_INCREASE_QUOTA_NAME,
    SE_LOAD_DRIVER_NAME
  };

  for (std::size_t indx1 = 0; indx1 < std::size (text_ids); ++indx1)
  {
    TOKEN_PRIVILEGES tkp;

    if (!LookupPrivilegeValue (0, text_ids[indx1], &tkp.Privileges[0].Luid))
    {
      ::libs::utility::checks::throw_exception ("failed");
      res = false;
      continue;
    }

    tkp.PrivilegeCount           = 1;
    tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    if (!AdjustTokenPrivileges (htk, false, &tkp, 0, ::libs::utility::casts::reinterpret_cast_helper< PTOKEN_PRIVILEGES > (0), 0))
    {
      ::libs::utility::checks::throw_exception ("failed");
      res = false;
      continue;
    }
  }

  CloseHandle (htk);
  htk = 0;
  ::libs::utility::checks::throw_ifn_WIN32_STATE (res, "CloseHandle");
}
}   // namespace libs::utility::platforms::win32
