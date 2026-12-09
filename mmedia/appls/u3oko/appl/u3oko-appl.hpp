#pragma once
/**
\file       u3oko-appl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace appls::u3oko::appl
{
/// Реализация модуля приложения для тестирования производительности системы
class U3OkoAppl final : public ::libs::ilink::appl::root::RootModule
{
  public:
  U3OkoAppl ();
  virtual ~U3OkoAppl () = default;

  private:
  //  internal types
  U3_ADD_SUPER_CLASS (::libs::ilink::appl::root::RootModule)

  // RootModule overrides
  auto appl_init_int (const syn::InitApplication&) -> void override;
  auto init_links_int (const syn::InitApplication&) -> void override;
  auto update_catch_funcs_int () -> void override;
  auto appl_deinit_int () -> bool override;

  // BaseModule overrides
  auto get_recv_link_int () -> recv_links_type override;
};
}   // namespace appls::u3oko::appl
