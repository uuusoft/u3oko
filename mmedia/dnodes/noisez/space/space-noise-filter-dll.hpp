#pragma once
/**
\file       space-noise-filter-dll.hpp
\date       01.01.2016
\author     Erashov Anton erashov2026@proton.me
\brief      Файл интерфейса типа для фильтрации иозображения в пространственной области
*/

namespace dnodes::noisez::space
{
/// Узел графа обработки данных для фильтрации изображения в простраственной области
class Filter final :
  public ::libs::icore::impl::base::obj::dll::IFilter,
  protected ::libs::icore::impl::base::obj::dll::FilterImpl< InfoFilter >
{
  public:
  Filter ()          = default;
  virtual ~Filter () = default;

  private:
  // internal types
  U3_ADD_SUPER_CLASS (::libs::icore::impl::base::obj::dll::FilterImpl< InfoFilter >)

  // IFilter overrides
  auto load_int (syn::FilterInfo*, const ::pugi::xml_named_node_iterator&) -> void override;
  auto transform_int (syn::TransformInfo&) -> void override;
  auto call_int (syn::CallInterfInfo&) -> void override;

  // internal
  auto init_pts (syn::ConnectInfo*) -> void;
  auto itransform () -> void;
  /// Вспомогательная функция для обновления текущей реализации фильтрации
  /// Выбор делается на основе свойства, загруженного из xml
  auto update_impl () -> void;

  IFilterImpl::uniq_ptr impl_;   //< Поле реализация фильтрации, выбирается на основе параметра из xml файла конфигурации
};
}   // namespace dnodes::noisez::space
