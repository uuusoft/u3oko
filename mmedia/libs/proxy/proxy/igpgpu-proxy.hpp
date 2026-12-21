#pragma once
/**
\file       igpgpu-proxy.hpp
\author     Erashov Anton erashov2026@proton.me
\date       20.12.2026
*/
#if 0
namespace libs::proxy
{
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_dgpgpu () -> ::libs::gpgpu::IGPGPUService::raw_ptr;

auto
IGPGPUProxy::instance (const std::string& dll_path) -> IGPGPUProxy::raw_ptr
{
  static IGPGPUProxy g_inst (dll_path);
  return &g_inst;
}


auto
IGPGPUProxy::impl () -> IImpl::raw_ptr
{
  ::libs::utility::checks::throw_if (false == (bool) creator_);
  IImpl::raw_ptr ret = creator_ ();
  ::libs::utility::checks::throw_if (nullptr == ret);
  return ret;
}


IGPGPUProxy::IGPGPUProxy (const std::string& dll_path)
{
#  if (U3_BUILD_AS_MONOLITH == 1)
  U3_MARK_UNUSED_HERE (lib_);
  creator_ = create_impl_vdd_dgpgpu;
#  else

  boost::filesystem::path cpath (dll_path);
  cpath /= ::libs::utility::dlls::decorate_dll_name ("vdd_dgpgpu");
  lib_.load (cpath, boost::dll::load_mode::rtld_now | boost::dll::load_mode::search_system_folders);
  creator_ = ::boost::dll::import_symbol< create_igpgpu_func_type > (cpath, "create_impl_vdd_dgpgpu");

#  endif
  ::libs::utility::checks::throw_if (false == (bool) creator_);
}
}   // namespace libs::proxy
#endif

#if 0
namespace libs::proxy
{
class IGPGPUProxy final
{
  public:
  //  ext types
  using IImpl                   = ::libs::gpgpu::IGPGPUService;
  using create_igpgpu_func_type = auto() -> IImpl::raw_ptr;

  U3_ADD_POINTERS_TO_SELF (IGPGPUProxy)
  U3_ADD_DELETE_MOVE_COPY (IGPGPUProxy)

  static auto instance (const std::string&) -> IGPGPUProxy::raw_ptr;
  auto        impl () -> IImpl::raw_ptr;

  private:
  explicit IGPGPUProxy (const std::string&);
  ~IGPGPUProxy () = default;

  std::function< create_igpgpu_func_type > creator_;   //<
  ::libs::utility::dlls::dll_type          lib_;       //<
};
}   // namespace libs::proxy
#endif
