/**
\file       loader-file-impl.cpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-libs-iproperties-xml-includes-int.hpp"
#include "mmedia/libs/proxy/proxy/iproperties-proxy.hpp"
#include "loader-file-impl.hpp"

namespace libs::iproperties::xml::general
{
auto
is_special_folder_for_libs (const appl_paths::Paths& path_type) -> bool
{
#if (U3_BUILD_AS_MONOLITH == 1)
  return appl_paths::Paths::bins == path_type || appl_paths::Paths::emulate_bins == path_type;
#else
  return false;
#endif
}

LoaderFileImpl::LoaderFileImpl (InitLoaderInfo info) :
  iinfo_ (std::move (info))
{
}


auto
LoaderFileImpl::get_enum_int (
  const appl_paths::Paths& path_type,
  syn::NodeEnumFiles&      enum_files,
  const std::string&       mask) -> void
{
  enum_files.clear ();

  if (is_special_folder_for_libs (path_type))
  {
    enum_files.files_ = ::libs::proxy::get_list_dnodes_as_libs ();
    return;
  }

  const std::string root { iinfo_.paths_->get_path (path_type) };
  ::libs::utility::checks::throw_if (false == ::libs::utility::files::is_folder (root), "root not folder:" + root);

  constexpr auto sub_folders { ::libs::utility::files::IncludeSubFolders::enabled };
  constexpr auto files { ::libs::utility::files::IncludeFiles::enabled };
  constexpr auto recur { ::libs::utility::files::Recursives::enabled };

  ::libs::utility::files::get_files (
    root,
    enum_files,
    { .include_fiolders_ = sub_folders, .include_files_ = files, .recursive_ = recur },
    ::libs::utility::files::DefaultFileMask (mask));
}


auto
LoaderFileImpl::is_exist_file_int (
  const std::string&       file_name,
  const appl_paths::Paths& path_type) const -> bool
{
  if (is_special_folder_for_libs (path_type))
  {
    auto files = ::libs::proxy::get_list_dnodes_as_libs ();
    for (const auto& file : files)
    {
      if (file.name_ == file_name)
      {
        return true;
      }
    }
    return false;
  }

  const auto dir_path { iinfo_.paths_->get_path (path_type) };
  const auto file_path { ::libs::utility::files::make_path (dir_path, file_name) };
  return ::libs::utility::files::is_file_exist (file_path);
}


auto
LoaderFileImpl::is_exist_folder_int (
  const std::string&       file_name,
  const appl_paths::Paths& path_type) const -> bool
{
  return is_exist_file_int (file_name, path_type);
}


auto
LoaderFileImpl::get_int (
  const std::string&       file_name,
  const appl_paths::Paths& path_type,
  syn::IBlockMem::ptr&     ret) -> bool
{
  const auto dir_path { iinfo_.paths_->get_path (path_type) };
  const auto file_path { ::libs::utility::files::make_path (dir_path, file_name) };
  return ::libs::utility::files::load_file2mem (file_path, ret);
}
}   // namespace libs::iproperties::xml::general
