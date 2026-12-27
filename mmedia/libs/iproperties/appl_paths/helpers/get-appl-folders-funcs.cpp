/**
\file       get-appl-folders-funcs.cpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../-libs-iproperties-includes-int.hpp"
#include "../-libs-iproperties-appl-paths-includes.hpp"
#include "get-appl-folders-funcs.hpp"

namespace libs::iproperties::appl_paths::helpers
{
auto
get_appl_folder (const std::string& name_appl) -> std::string
{
  ::libs::utility::checks::throw_if (name_appl.empty (), "name_appl empty");
  std::string ret;

#ifdef U3_OS_WIN32_DESKTOP

  char tbuf[3 * MAX_PATH];
  tbuf[0] = '\0';
  const auto hr { SHGetFolderPathA (0, CSIDL_LOCAL_APPDATA, 0, SHGFP_TYPE_DEFAULT, tbuf) };
  ::libs::utility::check::throw_if (FAILED (hr), "SHGetFolderPathA:{}", hr);
  ret = ::libs::utility::files::make_path (std::string (tbuf), name_appl);

#elif defined(U3_OS_ANDROID)

  ret = get_current_folder ();
  ret.clear ();

#else
  ret = get_current_folder ();
#endif

  return ret;
}


auto
get_data_folder (
  const std::string& name_appl,
  const std::string& name_service) -> std::string
{
  std::string ret;

#if defined(U3_OS_WIN32_DESKTOP) || \
  defined(U3_OS_GNU_LINUX) ||       \
  defined(U3_OS_RASPBERRY) ||       \
  defined(U3_OS_MACX_DESKTOP) ||    \
  defined(U3_OS_ORANGE_PI)

  ret = get_appl_folder (name_appl);

#elif defined(U3_OS_ANDROID)
  auto*                           orinfo { iproperties::helpers::get_shared_prop_os () };
  syn::ISharedProperty::lock_type lock { orinfo->get_sync () };
  ret = orinfo->get_mdata_lockfree ();
#else
#  error select OS
#endif

  return ::libs::utility::files::make_path (ret, name_service);
}
}   // namespace libs::iproperties::appl_paths::helpers
