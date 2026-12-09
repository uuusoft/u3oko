#pragma once
/**
\file       dll-mock.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
namespace libs::utility::dlls
{
/// Тип для гарантированного удержания в памяти всех загруженных модулей, даже если они уже не нужны
/// Количество расхода памяти при этом незначительно (несколько десятков мегабайт в худшем случае)
/// И при этом мы избегаем сбоев при работе с объектами, порожденными различными модулями
struct DllMock final {
  auto
  is_loaded () const -> bool
  {
    return true;
  }

  auto
  load (const std::string& path, int) -> void
  {
    path_ = path;
  }

  auto
  unload () -> void
  {
  }

  operator bool () const
  {
    return true;
  }

  auto
  location () const -> ::boost::filesystem::path
  {
    return ::boost::filesystem::path { path_ };
  }

  private:
  std::string path_ { "DllMock::default_path" };
};

#if (U3_BUILD_AS_MONOLITH == 1)
using dll_type = DllMock;
#else
using dll_type = boost::dll::shared_library;
#endif
}   // namespace libs::utility::dlls
