#pragma once
/**
\file       imcaller.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2016
*/

namespace libs::optim::mcalls
{
class IMCaller
{
  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (IMCaller)
  U3_ADD_DELETE_MOVE_COPY (IMCaller)

  virtual ~IMCaller () = default;

  /// Функция установки количества рабочих потоков
  /// \param[in]  count  количество рабочих потоков
  virtual auto set_count_threads (std::uint16_t) -> void = 0;

  /// Функция возращает количество рабочих потоков
  /// \return количество рабочих потоков
  virtual auto get_count_threads () const -> std::uint16_t = 0;

  // EAI-REFACT
  /// Функция для вызова алгоритма, с использованием нескольких потоков исполнения одновременно
  virtual auto mthreads_call (
    const ::libs::core::graph::NodeId&,
    const MTFuncInfo&,
    ::libs::optim::io::MCallInfo&,
    syn::ExpandedTimes&,
    const std::uint16_t = 0) -> void = 0;

  protected:
  IMCaller () = default;
};
}   // namespace libs::optim::mcalls
