/**
\file       load_file2mem_func.cpp
\date       23.02.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-utility-lib-includes-int.hpp"
#include "libs-helpers-files-includes.hpp"
#include "get_files_func.hpp"
#include "load_file2mem_func.hpp"

namespace libs::utility::files
{
auto
load_file2mem (
  const std::string&                    file_path,
  ::libs::utility::mem::IBlockMem::ptr& ret) -> bool
{
  ::libs::utility::checks::throw_ifn (!file_path.empty ());
  ret.reset ();

  std::ifstream file (file_path, std::ios::binary | std::ios::in);
  auto          mem_allocator { ::services::mems::impl::BlockMemAllocatorProxy::instance ()->impl () };

  if (!mem_allocator)
  {
    U3_XLOG_ERROR ("empty allocator:{}", file_path);
    return false;
  }
  if (!file.is_open ())
  {
    U3_XLOG_ERROR ("open file:{}", file_path);
    return false;
  }

  file.ignore (std::numeric_limits< std::streamsize >::max ());

  const auto size = file.gcount ();
  if (size <= 0)
  {
    // U3_XLOG_MARK ("load_file2mem: open empty file for load: " << file_path);
    // return false;
  }

  file.clear ();
  file.seekg (0, std::ios::beg);
  ret = mem_allocator->alloc (size);
  ret->set_size (size);
  file.read (::services::mems::helpers::get_as< char > (ret.get ()), size);
  //::services::mems::helpers::get_as< char > (ret.get ())[size] = '\0';
  return true;
}


auto
save_mem2file (
  const std::string&                          file_path,
  const ::libs::utility::mem::IBlockMem::ptr& buf) -> bool
{
  std::ofstream file (file_path, std::ios::binary | std::ios::out | std::ios::ate);
  ::libs::utility::checks::throw_ifn (!file_path.empty ());

  if (!file.is_open ())
  {
    U3_XLOG_ERROR ("open file:{}", file_path);
    return false;
  }

  file.write (::libs::utility::casts::reinterpret_cast_helper< char* > (buf->get ()), buf->get_size ());
  return true;
}


auto
is_file_exist (const std::string& file_path) -> bool
{
  ::libs::utility::checks::throw_ifn (!file_path.empty ());
  std::error_code error;
  return std::filesystem::exists (file_path, error);
}


auto
get_file_size (const std::string& path2file) -> std::size_t
{
  ::libs::utility::checks::throw_ifn (!path2file.empty ());
  std::ifstream file (path2file, std::ios::binary | std::ios::in | std::ios::ate);

  if (!file.is_open ())
  {
    U3_XLOG_WARN ("open file, skip path {}", path2file);
    return 0;
  }
  return file.tellg ();
}
}   // namespace libs::utility::files
