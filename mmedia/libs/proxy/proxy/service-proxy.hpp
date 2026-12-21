#pragma once
/**
\file       service-proxy.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::proxy
{
template<
  typename TTService,
  TTService::raw_ptr (*static_create_func) () >
class ServiceProxy final
{
  public:
  //  ext types
  using service_raw_ptr      = typename TTService::raw_ptr;
  using raw_create_func_type = auto() -> service_raw_ptr;
  using create_func_type     = std::function< raw_create_func_type >;

  // U3_ADD_POINTERS_TO_SELF (ServiceProxy< TTService, static_create_func >)
  // U3_ADD_DELETE_MOVE_COPY (ServiceProxy< TTService, static_create_func >)
  U3_ADD_POINTERS_TO_SELF (ServiceProxy)
  U3_ADD_DELETE_MOVE_COPY (ServiceProxy)

  inline static auto
  instance (
    const std::string& dllpath,
    std::string_view   dllname,
    std::string_view   funcname) -> ServiceProxy::raw_ptr
  {
    static ServiceProxy g_inst (dllpath, dllname, funcname);
    return &g_inst;
  }

  auto
  impl () -> service_raw_ptr
  {
    ::libs::utility::checks::throw_if (false == (bool) creator_);
    service_raw_ptr ret = creator_ ();
    ::libs::utility::checks::throw_if (nullptr == ret);
    return ret;
  }

  private:
  explicit ServiceProxy (
    const std::string& dllpath,
    std::string_view   dllname,
    std::string_view   funcname)
  {
#if (U3_BUILD_AS_MONOLITH == 1)
    U3_MARK_UNUSED_HERE (lib_);
    creator_ = static_create_func;
#else
    boost::filesystem::path cpath (dllpath);
    cpath /= ::libs::utility::dlls::decorate_dll_name (std::string (dllname));
    lib_.load (cpath, boost::dll::load_mode::rtld_now | boost::dll::load_mode::search_system_folders);
    creator_ = ::boost::dll::import_symbol< raw_create_func_type > (lib_, std::string (funcname).c_str ());
#endif
    ::libs::utility::checks::throw_if (false == (bool) creator_);
  }

  ~ServiceProxy () = default;

  create_func_type                creator_;   //< Функция создания релизации через dll
  ::libs::utility::dlls::dll_type lib_;       //<
};
}   // namespace libs::proxy
