#pragma once
/**
\file       nv21_rgb24.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::optim::convert::nv21_rgb24
{
auto alu (::libs::optim::io::MCallInfo& info) -> void;
auto sse2 (::libs::optim::io::MCallInfo& info) -> void;
auto avx1 (::libs::optim::io::MCallInfo& info) -> void;
auto avx2 (::libs::optim::io::MCallInfo& info) -> void;
auto neon (::libs::optim::io::MCallInfo& info) -> void;
}   // namespace libs::optim::convert::nv21_rgb24
