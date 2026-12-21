#pragma once
/**
\file       -modules-appl-const-vals.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace modules::mappl
{
using main_appl_func_type = int (int argc, char* argv[]);
}

namespace modules::mappl::consts
{
inline constexpr std::string_view name_mfunc { "main_impl" };   //<
inline constexpr std::string_view module_name_not_found { "module-name-not-found" };

#ifdef U3_OS_ANDROID
inline constexpr std::string_view module_name { "libappl_u3oko" };
#else
inline constexpr std::string_view module_name { "appl_u3oko" };
#endif
}   // namespace modules::mappl::consts
