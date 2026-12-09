#pragma once
/**
\file       in-proc-loader-code.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::ilink::loader
{
/// Загрузчик кода в пространство процесса
class InProcLoaderCode final : public ILoaderCodeImpl
{
  public:
  InProcLoaderCode ();
  ~InProcLoaderCode ();

  auto thread_func_impl (std::uint32_t) -> void;
  auto thread_postfunc_impl (std::uint32_t) -> void;

  private:
  //  internal typess
  using iappl_uptr_type = std::unique_ptr< ::libs::link::appl::IApplicationProxy >;

  //  ILoaderCodeImpl overrides
  auto is_load_int () const -> bool override;
  auto unload_int (bool) -> bool override;
  auto load_int (const syn::CreateInfo*, const std::string&, const std::string&) -> void override;

  /// Вспомогательная функция, для установки имени библиотеки с кодом
  /// Выделена в отдельный код для проверок
  /// \param[in]  name_lib имя библиотеки
  auto set_name_lib (const std::string&) -> void;

  const syn::CreateInfo* info_ { nullptr };   //< Информация, использовання при создании объекта типа
  std::thread            child_thread_;       //< Рабочий поток испольнения кода для текущего процесса
  iappl_uptr_type        thread_appl_;        //< Прокси для доступа к функциям загруженного кода
  std::string            lib_name_;           //< Имя библиотеки, содержащей загружаемый код
  std::atomic_bool       thread_done_;        //< Флаг инициализации рабочего потока для теущего процесса
};
}   // namespace libs::ilink::loader
