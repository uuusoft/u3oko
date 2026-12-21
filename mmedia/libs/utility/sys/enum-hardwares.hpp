#pragma once
/**
\file       enum-hardwares.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::utility::sys
{
/// Перечисления типов различных частей аппаратного обеспечения
enum class Hardwares : std::uint32_t
{
  os      = 0x00,   //< Общая информация о ОС
  memory  = 0x01,   //< Колиество ОП в системе
  display = 0x02,   //< Параметры дисплея в системе
  cpu     = 0x03,   //< Параметры процессоров системы
  gpu     = 0x04,   //<
  dsp     = 0x05,   //<
  opencl  = 0x06,   //<
  opengl  = 0x07,   //<
  vulkan  = 0x08,   //<
  unknown = 0xFF    //< Не определенно для общности
};
}   // namespace libs::utility::sys
