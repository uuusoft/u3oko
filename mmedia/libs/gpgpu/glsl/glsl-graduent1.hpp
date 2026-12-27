#pragma once
/**
file        glsl-graduent1.hpp
\author     Erashov Anton erashov2026@proton.me
\date       27.12.2026
*/

#if (U3_ENABLED_VULKAN_SUPPORT)

namespace libs::gpgpu::glsl
{
// clang-format off
inline static constexpr std::string_view graduent1
{
R"(
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_int16 : require

layout (local_size_x = 64) in;

layout(set = 0, binding = 0) buffer DataBuffer {
  int16_t data[];
};
  
layout(push_constant) uniform PushConstants {
  int constant_to_add;
  uint num_elements;
} pcs;

void main() {
  uint idx = gl_GlobalInvocationID.x;
  if (idx < pcs.num_elements) {
    data[idx] += int16_t(pcs.constant_to_add);
  }
}
)"
};
// clang-format on
}   // namespace libs::gpgpu::glsl

#endif
