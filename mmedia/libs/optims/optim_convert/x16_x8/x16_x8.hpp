#pragma once
/**
\file       x16_x8.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::optim::convert::x16_x8
{
auto alu (::libs::optim::io::MCallInfo& info) -> void;
auto sse2 (::libs::optim::io::MCallInfo& info) -> void;
auto avx2 (::libs::optim::io::MCallInfo& info) -> void;
auto neon (::libs::optim::io::MCallInfo& info) -> void;
}   // namespace libs::optim::convert::x16_x8
