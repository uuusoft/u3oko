#pragma once
/**
\file       yuy2_y16.hpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/

namespace libs::optim::convert::yuy2_y16
{
auto alu (::libs::optim::io::MCallInfo& info) -> void;
auto sse2 (::libs::optim::io::MCallInfo& info) -> void;
auto avx2 (::libs::optim::io::MCallInfo& info) -> void;
auto neon (::libs::optim::io::MCallInfo& info) -> void;
}   // namespace libs::optim::convert::yuy2_y16
