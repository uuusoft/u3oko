#pragma once
/**
\file       events-module.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace modules::mevents::appl
{
auto process_error (syn::IEvent::ptr&, const std::string_view) noexcept -> void;

/// Реализация модуля для хранения событий системы
class EventsModule final : public ::libs::ilink::appl::leaf::LeafModule
{
  public:
  EventsModule ();
  virtual ~EventsModule () noexcept;

  private:
  U3_ADD_SUPER_CLASS (::libs::ilink::appl::leaf::LeafModule)

  friend auto free_error_callback (void*, int, const char*) -> void;

  //  IApplication overrides
  auto init_appl_data_int () -> void override;

  //  BaseModule overrides
  auto appl_init_int (const ::libs::link::appl::InitApplication&) -> void override;
  auto init_links_int (const ::libs::link::appl::InitApplication&) -> void override;
  auto init_proxys_int () -> void override;
  auto appl_deinit_int () -> bool override;
  auto update_catch_funcs_int () -> void override;
  auto get_recv_link_int () -> recv_links_type override;
  auto init_done_int () -> void override;

  //  LeafModule overrides
  auto catch_event_int (syn::IEvent::ptr&) -> bool override;
  auto is_now_thread_to_sleep_int (bool) -> bool override;

  auto check_process () -> void;
  auto error_callback (const std::string&) -> void;
  auto process_change_state_process (syn::IEvent::ptr&, syn::ChangeStateProcessEvent::raw_ptr) -> void;
  auto process_update_listener (syn::IEvent::ptr&, syn::UpdateListenerEventsMsg::raw_ptr) -> void;

  std::unique_ptr< impls::IEventModuleImpl > impl_;   //<
};
}   // namespace modules::mevents::appl
