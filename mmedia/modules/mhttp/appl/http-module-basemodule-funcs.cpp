/**
\file       http-module-basemodule-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       23.08.2018
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "-http-module-includes-int.hpp"
#include "mmedia/dnodes/terminals/video_sender/-video-sender-const-vals.hpp"
#include "-http-module-syn.hpp"
#include "http-module.hpp"

namespace modules::mhttp::appl
{
auto
HttpModule::appl_init_int (const syn::InitApplication& appinfo) -> void
{
  super::appl_init_int (appinfo);
  check_process ();
}


auto
HttpModule::init_links_int (const syn::InitApplication& appinfo) -> void
{
  U3_CALL_TRACE_DBG;
  auto lproxy { ::libs::ilink::LinkCreatorProxy::instance () };
  auto temp_link = lproxy->impl ()->get_listen (
    ::libs::link::CreateInfo (
      { { std::string (::libs::link::consts::text::id_appl_name), std::string (libs::ilink::consts::id_module_dll_mhttp) },
        { std::string (::libs::link::consts::text::id_lib_name), std::string (libs::ilink::consts::id_module_dll_mhttp) },
        { std::string (::libs::link::consts::text::id_size_shared_mem), ::libs::link::consts::sizes::buf_appl2http },
        { std::string (::libs::link::consts::text::id_module_links), ::libs::link::details::ModuleLinks::http },
        { std::string (::libs::link::consts::text::id_code_runs), ::libs::link::details::CodeRuns::appl } }));

  links_.set (syn::mids::http2appl, temp_link);

  //  Нужно установить свои связи в свойства разделяемые и спользовать их.
  {
    auto* proplinks { ::libs::iproperties::helpers::get_prop_links () };
    auto& links { proplinks->update_links_lockfree () };

    links.set (syn::mids::http2appl, links_[syn::mids::http2appl]);
    logger_ = links_[syn::mids::http2appl];
  }

  {
    auto [evnt, revnt] { ::libs::iproperties::helpers::create_event< syn::ChangeStateSubSysLogEvent > () };
    revnt->change_appl_info (
      ::libs::events_log::AppllPartLogInfo (
        ::libs::events_base::props::modules::log::LogLevels::info,
        ::modules::mhttp::appl::consts::module_name,
        ::libs::utility::log::get_module_version ()),
      "");

    revnt->set_start (true);
    links_[syn::mids::http2appl]->send_msg (evnt);
  }
}


auto
HttpModule::init_proxys_int () -> void
{
  super::init_proxys_int ();
  ::libs::utility::checks::throw_if (
    nullptr == ::libs::iproperties::helpers::cast_prop_demons ()->get_mem_lockfree (),
    "check create block mem allocator");
}


auto
HttpModule::appl_deinit_int () -> bool
{
  U3_CALL_TRACE_DBG;
  if (links_[syn::mids::http2appl])
  {
    auto [evnt, revnt] { ::libs::iproperties::helpers::create_event< syn::ChangeStateSubSysLogEvent > () };
    revnt->change_appl_info (
      ::libs::events_log::AppllPartLogInfo (
        ::libs::events_base::props::modules::log::LogLevels::info,
        ::modules::mhttp::appl::consts::module_name,
        ::libs::utility::log::get_module_version ()),
      "");

    revnt->set_start (false);
    links_[syn::mids::http2appl]->send_msg (evnt);
  }

  {
    auto* links { ::libs::iproperties::helpers::get_prop_links () };
    links->update_links_lockfree ().reset_link (syn::mids::http2appl);
  }

  links_[syn::mids::http2appl]->destroy ();
  links_.reset_link (syn::mids::http2appl);
  return true;
}


auto
HttpModule::update_catch_funcs_int () -> void
{
  super::update_catch_funcs_int ();

  catch_funcs_[syn::ChangeStateProcessEvent::gen_get_mid ()] =
    [this] (syn::IEvent::ptr& msg, bool forward, const syn::StateProcessEventExt& process_state) -> syn::IEvent::ptr {
    if (forward)
    {
      auto* props { ::libs::iproperties::helpers::cast_event< syn::ChangeStateProcessEvent > (msg) };
      ::libs::utility::checks::throw_if (nullptr == props);
      process_change_state_process (props);
      return syn::IEvent::ptr ();
    }
    return msg;
  };

  catch_funcs_[syn::WrapperHttpEvent::gen_get_mid ()] =
    [] (syn::IEvent::ptr& msg, bool forward, const syn::StateProcessEventExt& process_state) -> syn::IEvent::ptr {
    if (forward)
    {
      return ::libs::iproperties::helpers::cast_event< syn::WrapperHttpEvent > (msg)->get_msg ();
    }
    return msg;
  };

  catch_funcs_[syn::ZipDataEvent::gen_get_mid ()] =
    [this] (syn::IEvent::ptr& msg, bool forward, const syn::StateProcessEventExt& process_state) -> syn::IEvent::ptr {
    if (forward)
    {
      auto* props { ::libs::iproperties::helpers::cast_event< syn::ZipDataEvent > (msg) };
      ::libs::utility::checks::throw_if (nullptr == props);
      process_zip_data_event (props);
      return syn::IEvent::ptr ();
    }
    return msg;
  };
#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
  catch_funcs_[syn::RuntimeEvent::gen_get_mid ()] =
    [this] (syn::IEvent::ptr& msg, bool forward, const syn::StateProcessEventExt& process_state) {
      if (forward)
      {
        auto* props { ::libs::iproperties::helpers::cast_event< syn::RuntimeEvent > (msg) };
        ::libs::utility::checks::throw_if (nullptr == props);
        process_runtime (props);
        return syn::IEvent::ptr ();
      }
      return msg;
    };

  int_catch_funcs_[syn::MemResourceHttpEvent::gen_get_mid ()] =
    [this] (syn::IEvent::ptr& msg, bool forward, const syn::StateProcessEventExt& process_state) {
      auto* props { ::libs::iproperties::helpers::cast_event< syn::MemResourceHttpEvent > (msg) };
      ::libs::utility::checks::throw_if (nullptr == props);
      process_mem_resource (props);
      return msg;
    };
#endif
}
}   // namespace modules::mhttp::appl
