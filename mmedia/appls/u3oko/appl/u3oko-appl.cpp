/**
\file       benchmark-appl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2017
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../-appls-u3oko-includes-int.hpp"
#include "u3oko-appl.hpp"

namespace appls::u3oko::appl
{
U3OkoAppl::U3OkoAppl ()
{
  module_id_     = ::libs::ilink::consts::id_u3oko;
  ms_time_sleep_ = ::libs::link::consts::ms_wait_delay_special_msg_cycle;   //< особый модуль, который задействован в обработке сообщений от всех других, изменяем время ожидания следующего события в 0
}


auto
U3OkoAppl::appl_init_int (const syn::InitApplication& info) -> void
{
  super::appl_init_int (info);
}


auto
U3OkoAppl::init_links_int (const syn::InitApplication& info) -> void
{
  U3_CALL_TRACE;
  super::init_links_int (info);
  //  Устанавливаем свойства логирования
  links_[syn::mids::appl2log]->send_msg (appl_event_props_.module_log_);
  //  Устанавливаем свойства хранилища
  links_[syn::mids::appl2storage]->send_msg (appl_event_props_.storage_module_);
}


auto
U3OkoAppl::update_catch_funcs_int () -> void
{
  super::update_catch_funcs_int ();

  catch_funcs_[syn::CommandCodeEvent::gen_get_mid ()] =
    [this] (::libs::events::IEvent::ptr& msg, bool forward, const syn::StateProcessEventExt& process_state) -> syn::IEvent::ptr {
    if (forward)
    {
      auto* rmsg = ::libs::iproperties::helpers::cast_event< syn::CommandCodeEvent > (msg);
      U3_LOG_APPL_DEV ("catch CommandCodeEvent code:{}", rmsg->get_code ());
      stop_module_ = true;
      return {};
    }

    return msg;
  };

  catch_funcs_[syn::FrameDone::gen_get_mid ()] =
    [] (::libs::events::IEvent::ptr& msg, bool forward, const syn::StateProcessEventExt& process_state) -> syn::IEvent::ptr {
    if (forward)
    {
      // U3_LOG_APPL( "received syn::FrameDone" );
      return {};
    }
    return msg;
  };
}


auto
U3OkoAppl::appl_deinit_int () -> bool
{
  return super::appl_deinit_int ();
}


auto
U3OkoAppl::get_recv_link_int () -> ::libs::ilink::appl::base::BaseModule::recv_links_type
{
  return {
#if (U3_MODULES_ENABLE_GUI == 1)
    links_[syn::mids::appl2gui],
#endif
    links_[syn::mids::appl2mdata],
    links_[syn::mids::appl2http],
    links_[syn::mids::appl2log],
    links_[syn::mids::appl2events],
    links_[syn::mids::appl2storage],
    links_[syn::mids::appl2users]
  };
}
}   // namespace appls::u3oko::appl
