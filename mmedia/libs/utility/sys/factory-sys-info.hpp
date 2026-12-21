#pragma once
/**
\file       factory-sys-info.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::utility::sys
{
auto get_impl () -> ISysInfo::raw_ptr;
}
