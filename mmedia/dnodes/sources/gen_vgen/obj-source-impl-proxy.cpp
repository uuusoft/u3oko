/**
\file       obj-source-impl-proxy.cpp
\author     Erashov Anton erashov2026@proton.me
\date       20.05.2017
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "-gen-vgen-includes-int.hpp"
#include "mmedia/libs/proxy/proxy/gen-vgen-proxy.hpp"
#include "obj-source-impl-proxy.hpp"

namespace dnodes::sources::gen_vgen
{
ObjSourceImplProxy::ObjSourceImplProxy (const std::string& impl_name)
{
  U3_XLOG_DEV ("prepare capture impl:{}", impl_name);
  if (!impl_name.empty ())
  {
    init (impl_name);
  }
}


ObjSourceImplProxy::~ObjSourceImplProxy ()
{
  clear ();
}


auto
ObjSourceImplProxy::init (const std::string& impl_name) -> void
{
  clear ();

  ::libs::utility::checks::throw_if (impl_name.empty (), "empty impl name for capture");

  const std::string path { ::libs::iproperties::appl_paths::get_current_lib_folder () };
  const auto        dec_impl_name { ::libs::utility::dlls::decorate_dll_name (impl_name) };
  const std::string full_path { ::libs::utility::files::make_path (path, dec_impl_name) };

  impl_dll_.load (
    full_path.c_str (),
    boost::dll::load_mode::rtld_now | boost::dll::load_mode::search_system_folders);

#if (U3_BUILD_AS_MONOLITH == 1)
  func_get_  = ::libs::proxy::get_create_source_func (impl_name);
  func_free_ = ::libs::proxy::get_free_source_func (impl_name);
#else

  func_get_ = ::boost::dll::import_symbol< gen_lib::get_source_func_type > (
    impl_dll_, ::libs::utility::dlls::make_func_name_lib (impl_name, gen_lib::consts::name_get_func));

  func_free_ = ::boost::dll::import_symbol< gen_lib::free_source_func_type > (
    impl_dll_, ::libs::utility::dlls::make_func_name_lib (impl_name, gen_lib::consts::name_free_func));

#endif

  ::libs::utility::checks::throw_if (nullptr == func_get_ || nullptr == func_free_, "get-free-source-funcs not found");
  ::libs::utility::checks::throw_if (false == func_get_ (&impl_), "failed create source impl");
  ::libs::utility::checks::throw_if (false == (bool) impl_, "create func return empty impl");
  impl_->init ();
}


auto
ObjSourceImplProxy::clear () -> void
{
  if (func_free_ && impl_)
  {
    impl_->stop ();
    func_free_ (&impl_);
  }

  func_get_  = nullptr;
  func_free_ = nullptr;
  impl_      = nullptr;
}


auto
ObjSourceImplProxy::get_source_impl () -> gen_lib::ISourceImpl::raw_ptr
{
  // ::libs::utility::checks::test (impl_, "return empty source impl" + TOL-OG (impl_dll_.location ().string ()));
  return impl_;
}


auto
ObjSourceImplProxy::get_source_impl_lib () -> ::libs::utility::dlls::dll_type
{
  return impl_dll_;
}
}   // namespace dnodes::sources::gen_vgen
