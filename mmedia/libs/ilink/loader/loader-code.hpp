#pragma once
/**
\file       loader-code.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::ilink::loader
{
/// Загрузчик кода в пространство процесса. В зависимости от параметров или в отдельный процесс, или в текущий
class LoaderCode final
{
  public:
  LoaderCode () = default;
  ~LoaderCode ();

  /// Функция загрузки кода
  /// \param[in]  type       тип загрузки
  /// \param[in]  info       общая информация о параметрах
  /// \param[in]  name_proc  имя процесса
  /// \param[in]  name_lib   имя библиотеки
  /// \param[in]  args       аргументы
  /// \param[in]  cntx
  auto load (
    const syn::CodeRuns&,
    const syn::CreateInfo*,
    const std::string&,
    const std::string&) -> void;

  /// Функция проверки успешности загруженности кода в процесс
  /// \return true, если загрузка прошла успешно
  auto is_load () const -> bool;

  /// Функция выгрузки кода из процесса
  /// \param[in]  force  флаг принудительной (безусловной) выгрузки кода
  /// \return true, если выгрузка прошла успешно
  auto unload (bool) -> bool;

  private:
  ILoaderCodeImpl::uniq_ptr impl_;   //< Реализация, выбранная в зависимости от способа загрузки кода относительно процесса
};
}   // namespace libs::ilink::loader
