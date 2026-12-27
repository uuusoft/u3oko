#pragma once
/**
file        slang-skip.hpp
\author     Erashov Anton erashov2026@proton.me
\date       20.12.2026
*/

#if (U3_ENABLED_VULKAN_SUPPORT)

namespace libs::gpgpu::slang
{
// clang-format off
inline static constexpr std::string_view skip
{
R"(
#version 430 core
layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void main() {}
)"
};
// clang-format on
}   // namespace libs::gpgpu::slang

#endif
