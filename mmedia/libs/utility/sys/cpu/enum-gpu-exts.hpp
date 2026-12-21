#pragma once
/**
\file       enum-gpu-exts.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::utility::sys::cpu
{
enum class GpuExts : std::uint32_t
{
  usual   = 0x00,   //<
  max     = 0x01,   //<
  min     = 0x02,   //<
  opencl  = 0x03,   //<
  vulkan  = 0x04,   //<
  unknown = 0xFF    //<
};
}   // namespace libs::utility::sys::cpu
