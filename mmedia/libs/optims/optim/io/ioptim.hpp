#pragma once
/**
\file       iincludes.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::optim::io
{
/// Структура для группировки параметров инициализации интерфейса по управлению оптимизированными алгоритмами
struct TInit final {
  explicit TInit (
    const syn::CpuExts& ext = syn::CpuExts::usual,
    const syn::GpuExts& gpu = syn::GpuExts::usual) :
    ext_ (ext),
    gpu_ (gpu)
  {
  }

  syn::CpuExts ext_ { syn::CpuExts::usual };   //<
  syn::GpuExts gpu_ { syn::GpuExts::usual };   //<
};

/// Интерфейс для управления всеми доступными в системе оптимизированными алгоритмами
class IOptim
{
  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (IOptim)

  /// Функция возвращает по запросу реализацию оптимизированного алгоритма
  virtual auto get (const qoptim&) -> hioptim = 0;

  /// Функция обновляет реализацию оптимизированного алгоритма
  virtual auto sync_impl (const TInit&) -> void = 0;

  protected:
  IOptim ()          = default;
  virtual ~IOptim () = default;
};
}   // namespace libs::optim::io
