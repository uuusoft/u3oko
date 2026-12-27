#pragma once
/**
\file       get-appl-folders-funcs.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::iproperties::appl_paths::helpers
{
auto get_appl_folder (const std::string&) -> std::string;
auto get_data_folder (const std::string&, const std::string&) -> std::string;
}   // namespace libs::iproperties::appl_paths::helpers
