#pragma once
/**
\file       iapp-paths.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

// U3-REFACT
namespace libs::link::appl
{
struct InitApplication;
}

namespace libs::iproperties::appl_paths
{
/// Интерфейс "файловые пути приложения"
/// Обеспечивает (вне зависимости от ОС), генерацию путей и их валидацию
class IAppPaths
{
  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (IAppPaths)
  U3_ADD_DELETE_MOVE_COPY (IAppPaths)

  virtual ~IAppPaths () = default;

  /// Функция полного конструирования объекта
  /// \param[in]  appl_info
  virtual auto load_paths (const ::libs::link::appl::InitApplication&) -> void = 0;

  /// Функция получения конечного подкаталога по типу пути
  /// \param[in]  type тип пути
  /// \return     строка полного пути
  virtual auto get_path (const appl_paths::Paths&) const -> std::string = 0;

  /// Функция получения конечного подкаталога по типу пути
  /// \param[in]  type тип пути
  /// \return     строка конечного подкаталога
  virtual auto get_path_suffix (const appl_paths::Paths&) const -> std::string = 0;

  protected:
  IAppPaths () = default;
};
}   // namespace libs::iproperties::appl_paths
