/**
\file       isystem-property.cpp
\author     Erashov Anton erashov2026@proton.me
\date       02.03.2022
*/
#include "../../-libs-iproperties-includes-int.hpp"
#include "isystem-property.hpp"

namespace libs::iproperties::vers::system
{
ISystemProperty::ISystemProperty ()
{
  // mthreads_  = std::make_shared< ::libs::optim::mcalls::IMCaller > ();
  appl_path_ = boost::filesystem::current_path ().string ();
}


auto
ISystemProperty::get_appl_lockfree () -> syn::ApplicationProp::craw_ptr const
{
  return main_appl_properties_;
}


auto
ISystemProperty::set_appl_lockfree (syn::ApplicationProp::raw_ptr ptr) -> void
{
  main_appl_properties_ = ptr;
}


auto
ISystemProperty::get_log_lockfree () -> syn::PropertyLogModuleEvent::craw_ptr const
{
  return module_log_props_;
}


auto
ISystemProperty::set_log_lockfree (syn::PropertyLogModuleEvent::raw_ptr ptr) -> void
{
  module_log_props_ = ptr;
}


auto
ISystemProperty::get_paths_lockfree () -> iproperties::appl_paths::IAppPaths::cptr const
{
  return appl_paths_;
}


auto
ISystemProperty::set_paths_lockfree (iproperties::appl_paths::IAppPaths::ptr& ptr) -> void
{
  appl_paths_ = ptr;
}


auto
ISystemProperty::get_appl_path_lockfree () -> std::string const
{
  return appl_path_;
}


auto
ISystemProperty::set_appl_path_lockfree (const std::string& str) -> void
{
  appl_path_ = str;
}


auto
ISystemProperty::get_mdata_lockfree () -> std::string const
{
  return data_path_;
}


auto
ISystemProperty::set_mdata_lockfree (const std::string& str) -> void
{
  data_path_ = str;
}


auto
ISystemProperty::get_mcalls_lockfree () -> ::libs::optim::mcalls::IMCaller::ptr
{
  return mthreads_;
}


void
ISystemProperty::set_mcalls_lockfree (::libs::optim::mcalls::IMCaller::ptr& ptr)
{
  mthreads_ = ptr;
}


auto
ISystemProperty::self_test_int () const -> bool
{
  ::libs::utility::checks::throw_if (appl_path_.empty ());
  ::libs::utility::checks::throw_if (data_path_.empty ());
  ::libs::utility::checks::throw_if (false == (bool) mthreads_);
  ::libs::utility::checks::throw_if (nullptr == main_appl_properties_);
  return appl_path_.empty () || data_path_.empty () || !mthreads_ || !main_appl_properties_ ? false : true;
}


auto
ISystemProperty::cast2top_int () -> void*
{
  return this;
}
}   // namespace libs::iproperties::vers::system
