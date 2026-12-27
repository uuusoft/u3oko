/**
\file       enum-priorities.cpp
\author     Erashov Anton erashov2026@proton.me
\date       11.05.2022
*/
#include "../-utility-lib-includes-int.hpp"
#include "enum-priorities.hpp"

namespace libs::utility::thread
{
auto
to_string (const Priorities& val) -> const std::string&
{
  static const boost::unordered_flat_map< Priorities, const std::string > vals {
    { Priorities::freeze, "freeze" },
    { Priorities::idle, "idle" },
    { Priorities::low, "low" },
    { Priorities::below_normal, "below_normal" },
    { Priorities::normal, "normal" },
    { Priorities::above_normal, "above_normal" },
    { Priorities::high, "high" },
    { Priorities::time_critical, "time_critical" },
    { Priorities::unknown, "unknown" }
  };

  auto fng { vals.find (val) };
  if (fng == vals.end ())
  {
    U3_XLOG_ERROR ("unknown Priorities:{}", std::to_underlying (val));
    fng = vals.find (Priorities::normal);
  }
  return fng->second;
}


auto
set_thread_priority (const std::thread::id& thread, const Priorities& val) -> void
{
  // EAI-TODO
  U3_XLOG_DEV ("skip set_thread_priority");
#ifdef U3_OS_WIN32_DESKTOP
#elif defined(U3_OS_ANDROID)
#elif defined(U3_OS_MACX_DESKTOP)
#elif defined(U3_OS_GNU_LINUX)
#elif defined(U3_OS_RASPBERRY)
#elif defined(U3_OS_ORANGE_PI)
#else
#  pragma error "unknown os type for set_thread_priority";
#endif
}


auto
get_thread_uid (const std::thread::id& id) -> std::size_t
{
  return std::hash< std::thread::id > {}(id);
}
}   // namespace libs::utility::thread
