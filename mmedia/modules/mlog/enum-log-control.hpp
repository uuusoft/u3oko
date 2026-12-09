#pragma once
/**
\file       enum-log-control.hpp
\author     Erashov Anton erashov2026@proton.me
\date       05.12.2026
*/

namespace modules::mlog
{
enum class LogControl : std::uint8_t
{
  disable = 0,     //<
  enable  = 1,     //<
  unknown = 0xFF   //<
};
}   // namespace modules::mlog
