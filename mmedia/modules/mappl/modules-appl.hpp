#pragma once
/**
\file       modules-appl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       20.05.2017
*/

namespace modules::mappl
{
inline syn::CpuInfo                g_cpu_informer;
inline syn::ISysInfo::raw_ptr      g_sys_info (nullptr);
inline syn::InitApplication        g_init_appl;
inline syn::IApplicationProxy::ptr g_module_appl;

auto check_process () -> bool;
auto up_links (const std::string&, std::int32_t, char*[]) -> void;
auto work_cycle () -> bool;
}   // namespace modules::mappl
