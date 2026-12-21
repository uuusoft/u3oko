#pragma once
/**
\file       isys-info.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::utility::sys
{
/// Интерфейс для получения информации об аппаратном обеспечении системы и его возможностях
class ISysInfo
{
  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (ISysInfo)

  virtual ~ISysInfo () = default;

  /// Получить текстовое описание к подсистеме
  virtual auto get (const Hardwares&) const -> std::string = 0;
  /// Получить количество процессоров в системе
  virtual auto count_cpu () const -> std::int16_t = 0;
};
}   // namespace libs::utility::sys
