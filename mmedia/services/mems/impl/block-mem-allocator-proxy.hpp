#pragma once
/**
\file       block-mem-allocator-proxy.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
extern "C" BOOST_SYMBOL_EXPORT services::mems::IBlockMemAllocator::raw_ptr create_mem_impl ();

namespace services::mems::impl
{
/// Одиночка в широком смысле. (для всего процесса, т.е. в том числе и для загружаемых модулей (dll/so))
/// Точка доступа к интерфейсу по выделению блоков памяти
class BlockMemAllocatorProxy final
{
  public:
  //  ext types
  using create_func_type  = IBlockMemAllocator::raw_ptr ();
  using bcreate_func_type = std::function< create_func_type >;
  using dll_type          = ::libs::utility::dlls::dll_type;

  U3_ADD_POINTERS_TO_SELF (BlockMemAllocatorProxy)
  U3_ADD_DELETE_MOVE_COPY (BlockMemAllocatorProxy)

  static auto
  instance (const std::string& dll_path = std::string ("")) -> BlockMemAllocatorProxy::raw_ptr
  {
    static BlockMemAllocatorProxy g_inst (dll_path);
    return &g_inst;
  }

  auto
  impl () -> IBlockMemAllocator::raw_ptr
  {
    ::libs::utility::checks::throw_if (false == (bool) creator_);
    IBlockMemAllocator::raw_ptr _ret = creator_ ();
    ::libs::utility::checks::throw_if (nullptr == _ret);
    return _ret;
  }

  private:
  BlockMemAllocatorProxy (const std::string& dll_path)
  {
#if (U3_BUILD_AS_MONOLITH == 1)
    U3_MARK_UNUSED_HERE (lib_);
    creator_ = create_mem_impl;
#else
    boost::filesystem::path _cpath (dll_path);
    _cpath /= ::libs::utility::dlls::decorate_dll_name ("mems");
    lib_.load (_cpath, boost::dll::load_mode::rtld_now | boost::dll::load_mode::search_system_folders);
    creator_ = ::boost::dll::import_symbol< create_func_type > (_cpath, "create_mem_impl");
#endif
    ::libs::utility::checks::throw_if (false == (bool) creator_);
  }

  ~BlockMemAllocatorProxy () = default;

  dll_type          lib_;       //< Загруженная библиотека по работе с памятью
  bcreate_func_type creator_;   //< Функция создания реализации функционала в dll/so
};
}   // namespace services::mems::impl
