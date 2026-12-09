#pragma once
/**
\file       init-application.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Объявление структура для инициализации приложения
*/

namespace libs::link::appl
{
/// Структура для группировки данных по инициализации модуля приложения связи
struct InitApplication final {
  public:
  InitApplication ()  = default;
  ~InitApplication () = default;

  auto
  check () const -> bool
  {
    return company_name_.empty () || appl_name_.empty () || service_name_.empty () ? false : true;
  }

  std::string service_name_ { consts::text::defaults::service_name };   //< Имя сервиса, опциональное
  std::string company_name_ { consts::text::defaults::company_name };   //< Имя компании-разработчика модуля
  std::string appl_name_ { consts::text::defaults::appl_name };         //< Имя приложения
  std::string lib_name_ {};                                             //< Имя файла с разделяемым кодом, который содержит в себе модуль приложения
};
}   // namespace libs::link::appl
