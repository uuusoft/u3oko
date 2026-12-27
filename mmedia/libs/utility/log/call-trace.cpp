/**
\file       call-trace.cpp
\author     Erashov Anton erashov2026@proton.me
\date       12.08.2026
*/
#include "../-utility-lib-includes-int.hpp"
#include "log-source-place-func.hpp"

namespace libs::utility::log
{
const std::array< std::string, 16 > CallTrace::deep2off = {
  "",
  "\t",
  "\t\t",
  "\t\t\t",
  "\t\t\t\t",
  "\t\t\t\t\t",
  "\t\t\t\t\t\t",
  "\t\t\t\t\t\t\t",
  "\t\t\t\t\t\t\t\t",
  "\t\t\t\t\t\t\t\t\t",
  "\t\t\t\t\t\t\t\t\t\t",
  "\t\t\t\t\t\t\t\t\t\t\t",
  "\t\t\t\t\t\t\t\t\t\t\t\t",
  "\t\t\t\t\t\t\t\t\t\t\t\t\t",
  "\t\t\t\t\t\t\t\t\t\t\t\t\t\t",
  "|\t\t\t\t\t\t\t\t\t\t\t\t\t\t"
};


CallTrace::CallTrace (
  const std::string_view      info,
  const std::thread::id&      thread_id,
  const std::source_location& place) :

  place_ (std::move (place)),
  thread_id_ (thread_id),
  info_ (info)
{
  U3_XLOG_MARK ("--->{}: {}", clear_func_name (place_.function_name ()), info_);
  ++call_deep_;
}


CallTrace::~CallTrace ()
{
  --call_deep_;
  U3_XLOG_MARK ("<---{}: {}", clear_func_name (place_.function_name ()), info_);
}


auto
CallTrace::get_deep (std::uint32_t deep) const -> std::uint32_t
{
  return deep2off.size () > deep && deep > 0 ? deep : deep2off.size () - 1;
}
}   // namespace libs::utility::log
