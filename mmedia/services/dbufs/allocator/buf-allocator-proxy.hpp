#pragma once
/**
\file       buf-allocator-proxy.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2016
*/

#if (U3_BUILD_AS_MONOLITH == 1)
extern "C" BOOST_SYMBOL_EXPORT services::dbufs::allocator::IBufAllocator::raw_ptr create_dbufs_impl ();
#endif

namespace services::dbufs::allocator
{
/// Заместитель для доступа к реализации по управлению буферами
/// Является одиночкой только для статически линкуемых модулей (но сильнее этого и не требуется)
/// При этом сама реализация является одиночкой в сильном смылсе
/// В зависимости от типа сборки {U3_BUILD_AS_MONOLITH} либо настраивается на реализацию как функция либо загружает dll и ищет функцию в ней
class BufAllocatorProxy final
{
  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (BufAllocatorProxy)
  U3_ADD_DELETE_MOVE_COPY (BufAllocatorProxy)

  using raw_create_buf_func_type = IBufAllocator::raw_ptr ();
  using create_buf_func_type     = std::function< raw_create_buf_func_type >;

  /// Функция получения экземпляра заместителя
  /// \param[in]  dll_path путь к загружаемому коду реализации
  static auto
  instance (const std::string& dll_path) -> BufAllocatorProxy::raw_ptr
  {
    static BufAllocatorProxy g_inst (dll_path);
    return &g_inst;
  }

  /// Функция получения реализации по управлению буферам (реализации является гарантированно одиночкой для всего процесса системы)
  /// \return   реализацию
  auto
  impl () -> IBufAllocator::raw_ptr
  {
    ::libs::utility::checks::throw_if (false == (bool) creator_);
    IBufAllocator::raw_ptr _ret = creator_ ();
    ::libs::utility::checks::throw_if (nullptr == _ret);
    return _ret;
  }

  private:
  BufAllocatorProxy (U3_MARK_UNUSED const std::string& dll_path)
  {
#if (U3_BUILD_AS_MONOLITH == 1)
    U3_MARK_UNUSED_HERE (lib_);
    creator_ = create_dbufs_impl;
#else
    boost::filesystem::path cpath (dll_path);

    cpath /= ::libs::utility::dlls::decorate_dll_name ("dbufs");
    lib_.load (cpath.string (), boost::dll::load_mode::rtld_now | boost::dll::load_mode::search_system_folders);
    creator_ = boost::dll::import_symbol< raw_create_buf_func_type > (lib_, "create_dbufs_impl");
#endif
    ::libs::utility::checks::throw_if (false == (bool) creator_);
  }

  ~BufAllocatorProxy () = default;

  ::libs::utility::dlls::dll_type lib_;       //< Разделяемый код (dll/so), который содержит в себе реализацию некого интерфейса
  create_buf_func_type            creator_;   //< Собственно полученная из dll реализация
};
}   // namespace services::dbufs::allocator
