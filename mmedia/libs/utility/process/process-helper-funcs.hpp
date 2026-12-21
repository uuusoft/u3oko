#pragma once
/**
\file       process_funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/

namespace libs::utility::process
{
auto get_id () -> std::int32_t;
auto get_start_time () -> std::int64_t;
}   // namespace libs::utility::process
