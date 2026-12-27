#pragma once
/**
\file       get-properties-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
\brief      Набор вспомогательных функций доступа к конкретным свойствам для упрощения кода
*/

namespace libs::iproperties::helpers
{
auto get_storage () -> ::libs::properties::ISharedStorage::raw_ptr;
auto check_prop (const std::string_view) -> bool;
auto get_prop (const std::string_view) -> ::libs::properties::ISharedProperty::raw_ptr;
auto get_shared_prop_os () -> vers::system::ISystemProperty::raw_ptr;
auto get_spec_prop_os () -> void*;
auto check_prop_links () -> bool;
auto get_prop_links () -> ::libs::properties::vers::links::ILinksProperty::raw_ptr;
auto get_prop_demons () -> void*;
auto cast_prop_demons () -> vers::demon::IDemonsProperty::raw_ptr;
}   // namespace libs::iproperties::helpers
