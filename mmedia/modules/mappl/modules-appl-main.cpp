/**
\file       modules-appl-main.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Базовый файл системы, для загрузки всех связанных с ней модулей
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"

#ifdef U3_OS_WIN32_DESKTOP
// EAI-REFACT
#  include <shellscalingapi.h>
#endif

#include <regex>
#include "-module-appl-includes-int.hpp"
#include "modules-appl.hpp"

auto
signal_abort_process (int signal) -> void
{
  constexpr std::uint32_t             abort_cycle { 128 };
  static std::atomic< std::uint32_t > abort_counter { 0 };
  if (0 == abort_counter % abort_cycle)
  {
    U3_XLOG_WARN ("START abort process signal:{} abort_counter:{} abort_cycle:{}", signal, abort_counter.load (), abort_cycle);
    // std::abort ();   // debug
    std::exit (signal);
  }
  ++abort_counter;
}


auto
signal_stop_process (int signal) -> void
{
  constexpr std::uint32_t             stop_cycle { 128 };
  static std::atomic< std::uint32_t > stop_counter { 0 };
  if (::modules::mappl::g_module_appl && ::modules::mappl::g_module_appl->impl () && 0 == stop_counter)
  {
    U3_XLOG_MARK ("START stop process signal:{} stop_counter:{} stop_cycle:{}", signal, stop_counter.load (), stop_cycle);
    ::modules::mappl::g_module_appl->impl ()->appl_force_stop ();   // Без затей и блокировок, просто выставляем флаг.
  }
  else
  {
    U3_XLOG_MARK ("WAIT stop process signal:{} stop_counter:{} stop_cycle:{}", signal, stop_counter.load (), stop_cycle);
    if (stop_counter > stop_cycle)
    {
      // std::abort ();   // debug
      signal_abort_process (signal);
    }
  }
  ++stop_counter;
}


auto
prepare_process () -> void
{
  U3_CALL_TRACE_DBG;
  ::libs::ilink::appl::base::register_events_for_module ();
  auto istorage = ::libs::iproperties::helpers::get_storage ();

  istorage->set_prop (::libs::properties::consts::keys::demons_property, std::make_shared< ::modules::mappl::syn::IDemonsProperty > ());
  // основной поток практически ничего не делает, кроме реакции на сбои и прочее, поэтому приоритет у него наивысшый
  ::libs::utility::thread::set_thread_priority (std::this_thread::get_id (), ::libs::utility::thread::Priorities::time_critical);

#ifdef U3_OS_WIN32_DESKTOP
  SetProcessDpiAwareness (PROCESS_SYSTEM_DPI_AWARE);
  ::libs::utility::platforms::win32::add_process_privilage ();

#  if defined(U3_CNTRL_DEBUG)
  SetErrorMode (0);
  // Флаг _CRTDBG_CHECK_ALWAYS_DF резко замедляет выполнение кода, возможно его стоит включать в исключительных случаях
  _CrtSetDbgFlag (_CRTDBG_ALLOC_MEM_DF /*| _CRTDBG_CHECK_ALWAYS_DF*/ | _CRTDBG_CHECK_CRT_DF | _CRTDBG_LEAK_CHECK_DF);
#  else
  SetErrorMode (SEM_NOGPFAULTERRORBOX | SEM_FAILCRITICALERRORS);
#  endif
#endif

#if defined(U3_OS_WIN32_DESKTOP) || defined(U3_OS_GNU_LINUX) || defined(U3_OS_RASPBERRY) || defined(U3_OS_MACX_DESKTOP) || defined(U3_OS_ORANGE_PI)
  istorage->set_prop (::libs::properties::consts::keys::shared_os_property, std::make_shared< ::modules::mappl::syn::ISystemProperty > ());
  istorage->set_prop (::libs::properties::consts::keys::specific_os_property, std::make_shared< ::libs::iproperties::vers::system::SystemWin32Property > ());
#elif defined(U3_OS_ANDROID)
#else
#  error select OS
#endif
}


auto
init_process (int argc, char* argv[]) -> void
{
  const std::string curfolder = ::libs::iproperties::appl_paths::get_current_folder ();
  U3_CALL_TRACE_INFO ("argc:{} curfolder{}", argc, curfolder);
  ::modules::mappl::up_links (curfolder, argc, argv);
  ::libs::utility::checks::throw_if (false == ::modules::mappl::check_process (), "call check_process");

  ::modules::mappl::g_module_appl = std::make_shared< ::libs::link::appl::IApplicationProxy > (curfolder, ::modules::mappl::g_init_appl.lib_name_);
  ::modules::mappl::g_module_appl->impl ()->appl_init (::modules::mappl::g_init_appl);
}


auto
work_process () -> void
{
  ::modules::mappl::g_module_appl->impl ()->appl_work ();
}


auto
deinit_impl_application () -> void
{
  U3_CALL_TRACE;
  auto applimpl = ::modules::mappl::g_module_appl->impl ();
  ::libs::utility::checks::throw_if (nullptr == applimpl);
  applimpl->appl_deinit ();
}


auto
deinit_properties () -> void
{
  U3_CALL_TRACE;
  const auto& istorage = ::libs::iproperties::helpers::get_storage ();
  ::libs::utility::checks::throw_if (nullptr == istorage);
  istorage->reset_prop (::libs::properties::consts::keys::shared_os_property);
  // istorage->reset_prop ( ::libs::properties::consts::keys::demons_property );
}


auto
deinit_links () -> void
{
  U3_CALL_TRACE;
  ::libs::ilink::LinkCreatorProxy::raw_ptr lproxy = ::libs::ilink::LinkCreatorProxy::instance ();
  ::libs::utility::checks::throw_ifn (lproxy);
  // lproxy->impl ()->close_all ();
}


auto
deinit_process () -> void
{
  U3_CALL_TRACE;
  deinit_impl_application ();
  deinit_properties ();
  deinit_links ();
}


auto
setup_signals_catch () -> void
{
  U3_CALL_TRACE;
  std::signal (SIGINT, signal_stop_process);
  std::signal (SIGTERM, signal_stop_process);
  std::signal (SIGILL, signal_stop_process);
  std::signal (SIGFPE, signal_stop_process);
  std::signal (SIGSEGV, signal_stop_process);
  std::signal (SIGABRT, signal_stop_process);
  // std::signal (SIGILL, signal_abort_process);
  // std::signal (SIGFPE, signal_abort_process);
  // std::signal (SIGSEGV, signal_abort_process);
  // std::signal (SIGABRT, signal_abort_process);
}


extern "C" BOOST_SYMBOL_EXPORT auto
main_impl (int argc, char* argv[]) -> int
{
  U3_CALL_TRACE;
  int ret { 0 };

  try
  {
    setup_signals_catch ();
    prepare_process ();
    init_process (argc, argv);
    work_process ();
  }
  catch (boost::interprocess::interprocess_exception& excpt)
  {
    U3_XLOG_ERROR ("exception interprocess:{}", std::string (boost::diagnostic_information (excpt)));
    ret = -1;
  }
  catch (boost::exception& excpt)
  {
    U3_XLOG_ERROR ("exception boost:{}", std::string (boost::diagnostic_information (excpt)));
    ret = -2;
  }
  catch (std::exception& excpt)
  {
    U3_XLOG_ERROR ("what:{}", excpt.what ());
    ret = -3;
  }
  catch (...)
  {
    U3_XLOG_ERROR ("what:...");
    ret = -4;
  }

  deinit_process ();
  return ret;
}


auto
main (int argc, char* argv[]) -> int
{
  return main_impl (argc, argv);
}
