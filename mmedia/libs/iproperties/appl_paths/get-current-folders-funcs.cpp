/**
\file       get-current-folders-funcs.cpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../-libs-iproperties-includes-int.hpp"
#include "-libs-iproperties-appl-paths-includes.hpp"
#include "get-current-folders-funcs.hpp"

namespace libs::iproperties::appl_paths
{
auto
get_current_folder () -> std::string
{
  auto*                           orinfo { iproperties::helpers::get_shared_prop_os () };
  syn::ISharedProperty::lock_type lock { orinfo->get_sync () };
  const std::string               ret { orinfo->get_appl_path_lockfree () };
  ::libs::utility::checks::throw_if (ret.empty ());
  return ret;
}


auto
get_current_lib_folder () -> std::string
{
#ifdef U3_OS_ANDROID
  return {};
#else
  return get_current_folder ();
#endif
}
}   // namespace libs::iproperties::appl_paths
