#pragma once
/**
\file       check-bounds-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::utility::utils
{
/// Функция проверки значения формата плавающей точки одинарной точности на вырожденность
inline auto
check_float (float* val, float def_val = 0.0F) -> void
{
  ::libs::utility::checks::throw_ifn (val);
  const bool res { std::isnormal (*val) };
  if (!res)
  {
    ::libs::utility::checks::test (false, U3_FORMAT ("reset to :{} denormal:{}", def_val, *val));
    //  if its SNAN, QNAN or denorm reset to 0.0F
    *val = def_val;
  }
}

/// Функция безопасной коррекции значения в заданный диапазон
template< typename TTVal >
auto
check_bounds_inplace (
  TTVal&       val,
  const TTVal& min,
  const TTVal& max) -> void
{
  val = std::max< TTVal > (min, val);
  val = std::min< TTVal > (max, val);
}

/// Функция безпоасной коррекции значения в диапазон
template< typename TTVal >
auto
check_bounds (
  const TTVal& val,
  const TTVal& min,
  const TTVal& max) -> TTVal
{
  TTVal ret { val };
  check_bounds_inplace (ret, min, max);
  return ret;
}
}   // namespace libs::utility::utils
