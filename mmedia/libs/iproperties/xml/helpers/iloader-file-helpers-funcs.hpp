#pragma once
/**
\file       iloader-file-helpers-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       17.02.2022
*/

namespace libs::iproperties::xml::helpers
{
using func_enum_files_type = std::function< void (syn::NodeEnumFiles&, const std::string& add_root) >;   //<

auto
enum_files_function (
  syn::NodeEnumFiles&,
  const std::string&,
  const func_enum_files_type&) -> void;

auto copy_files (
  Loader&,
  const appl_paths::Paths&,
  const std::string&,
  const std::string&) -> void;
}   // namespace libs::iproperties::xml::helpers
