#pragma once
/**
\file       mtfunc-info.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::optim::mcalls
{
/// Структура для группировки параметров распределенного вызова
struct MTFuncInfo final {
  explicit MTFuncInfo (io::hioptim* pfunct = nullptr)
  {
    pfunc_ = pfunct;
  }

  ~MTFuncInfo () = default;

  auto
  reset () -> void
  {
    pfunc_           = nullptr;
    dest_div_koeffy_ = 1;
    dest_mul_koeffy_ = 1;

    src_align_.reset ();
    dst_align_.reset ();
  }

  auto
  is_empty () const -> bool
  {
    return nullptr == pfunc_ || !pfunc_->self_test () ? true : false;
  }

  auto
  self_test () const -> void
  {
    src_align_.self_test ();
    dst_align_.self_test ();
  }

  io::hioptim*  pfunc_ { nullptr };       //< рабочая функция
  Aligns        src_align_;               //< Выравнивание  по горизонтали в пикселях для всех буферов
  Aligns        dst_align_;               //< Выравнивание по горизонтали в пикселях для всех буферов
  std::uint32_t dest_div_koeffy_ { 1 };   //< Коэффициент деления по вертикали буфера назначения
  std::uint32_t dest_mul_koeffy_ { 1 };   //< Коэффициент умножения по вертикали буфера назначения
};
}   // namespace libs::optim::mcalls
