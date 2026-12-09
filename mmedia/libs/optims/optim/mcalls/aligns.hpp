#pragma once
/**
\file       aligns.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::optim::mcalls
{
struct Aligns final {
  Aligns ()  = default;
  ~Aligns () = default;

  auto
  reset () -> void
  {
    ax_ = 16;
    ay_ = 1;
  }

  auto
  self_test () const -> void
  {
    ::libs::utility::checks::throw_if (
      false == helpers::check_align_mcall (ax_),
      U3_FORMAT ("unaligned x:{}", ax_));

    ::libs::utility::checks::throw_if (
      false == helpers::check_align_mcall (ay_),
      U3_FORMAT ("unaligned y:{}", ay_));
  }

  std::uint32_t ax_ { 16 };   //< Выравнивание  по горизонтали в пикселях для всех буферов
  std::uint32_t ay_ { 1 };    //< Выравнивае по вертикали в пикселях для всех буферов
};
}   // namespace libs::optim::mcalls
