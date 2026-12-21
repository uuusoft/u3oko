#pragma once
/**
\file       mcall-info.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::optim::io
{
/// Структрура для группировки параметров, которые передаются функции при вызове в рабочем потоке
struct MCallInfo final {
  //  ext types
  using sources_type = std::vector< ::libs::optim::io::ProxyBuf >;
  using dests_type   = std::vector< ::libs::optim::io::ProxyBuf >;

  MCallInfo (const std::string& func_id = std::string (std::source_location::current ().function_name ())) :
    func_id_ (func_id)
  {
    srcs_.reserve (4);
    dsts_.reserve (4);
  }

  ~MCallInfo () = default;

  std::string   func_id_ { "MCallInfo::func_id::unknown" };   //<
  std::uint32_t thread_indx_ { 0 };                           //< Индекс потока, которому принадлежит данная копия структуры
  std::uint32_t count_threads_ { 0 };                         //< Количество рабочих потоков, используемых при данном вызове
  std::uint32_t full_height_src_ { 0 };                       //< Полная высота буфера источника, не может быть получена простым перемножением количества потоков на высоту части, т.к. высоты разные
  std::uint32_t full_height_dst_ { 0 };                       //< Полная высота буфера назначения, не может быть получена простым перемножением количества потоков на высоту части, т.к. высоты разные
  sources_type  srcs_;                                        //< Список буферов-источников данного потока
  dests_type    dsts_;                                        //< Список буферов-назначений данного потока
  MTFuncParams  params_;                                      //< Дополнительные произвольные параметры к функции
};

/// Тип функции для вызова алгоритма в рабочем потоке
using mtcall_func = auto (*) (::libs::optim::io::MCallInfo&) -> void;
}   // namespace libs::optim::io
