/**
\file       event-props-for-application.cpp
\date       02.03.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-libs-ilink-includes-int.hpp"
#include "-libs-ilink-appl-includes-int.hpp"
#include "event-props-for-application.hpp"

namespace libs::ilink::appl
{
auto
EventPropsForApplication::init () -> void
{
  U3_CALL_TRACE_DBG;
  main_appl_properties_ = ::libs::iproperties::helpers::create_event< syn::ApplicationProp > ().first;
  hardware_info_        = ::libs::iproperties::helpers::create_event< syn::InfoCPUEvent > ().first;
  module_log_           = ::libs::iproperties::helpers::create_event< syn::PropertyLogModuleEvent > ().first;
  storage_module_       = ::libs::iproperties::helpers::create_event< syn::PropertyStorageModuleEvent > ().first;
}
}   // namespace libs::ilink::appl
