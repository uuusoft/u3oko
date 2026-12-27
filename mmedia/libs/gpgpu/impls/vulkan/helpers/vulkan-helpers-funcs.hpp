#pragma once
/**
\file       vulkan-helpers-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       21.12.2026
*/

#if (U3_ENABLED_VULKAN_SUPPORT)

namespace libs::gpgpu::impls::vulkan::helpers
{
auto deviceTypeToString (VkPhysicalDeviceType) -> std::string;
auto physicalDevicePropertiesToString (const VkPhysicalDeviceProperties&) -> std::string;
auto compileGlslToSpirv (const std::string_view, const std::string& = "compute_shader") -> std::vector< uint32_t >;
}   // namespace libs::gpgpu::impls::vulkan::helpers

#endif
