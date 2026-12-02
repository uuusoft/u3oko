/**
\file       state-process-event-ext.cpp
\date       02.03.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-libs-ilink-includes-int.hpp"
#include "-libs-ilink-appl-includes-int.hpp"
#include "state-process-event-ext.hpp"

namespace libs::ilink::appl
{
auto
StateProcessEventExt::reset () -> void
{
  super::reset ();
  source_.reset ();
  dest_.reset ();
}


auto
to_string (const StateProcessEventExt& obj) -> std::string
{
  std::string ret = ::libs::link::to_string (obj);
  ret += ", msg " + (obj.msg_ ? std::string { obj.msg_->get_mid () } : "empty");
  return ret;
}
}   // namespace libs::ilink::appl
