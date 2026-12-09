#pragma once
/**
\file       state-process-event-ext.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
\brief      Файл объявления типа хранения состония обработки события внутри основного модуля
*/

namespace libs::ilink::appl
{
/// Структура для расширения базового типа необходимим свойствами  для хранения состояния обработки события
class StateProcessEventExt final : public ::libs::link::StateProcessEvent
{
  public:
  StateProcessEventExt ()          = default;
  virtual ~StateProcessEventExt () = default;

  auto reset () -> void;

  ::libs::link::ILink::ptr source_;   //< Источник события Используется для завершения транзакции
  ::libs::link::ILink::ptr dest_;     //< Получатель события Используется для его обработки и формирования результат

  private:
  // internal types
  U3_ADD_SUPER_CLASS (::libs::link::StateProcessEvent)
};

/// Вспомогательная функция для преобразования структуры в строку
/// Для трассировки
auto to_string (const StateProcessEventExt&) -> std::string;
}   // namespace libs::ilink::appl
