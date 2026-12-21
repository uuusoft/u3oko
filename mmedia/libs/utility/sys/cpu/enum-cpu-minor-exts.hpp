#pragma once
/**
\file       enum-cpu-minor-exts.hpp
\author     Erashov Anton erashov2026@proton.me
\date       02.06.2022
*/

namespace libs::utility::sys::cpu
{
enum class CpuMinorExts : std::uint32_t
{
  empty   = 0x00,   //<
  fma     = 0x01,   //< FMA
  f16c    = 0x02,   //< F16C
  rdrand  = 0x03,   //< RDRAND
  unknown = 0xFF    //<
};
}   // namespace libs::utility::sys::cpu
