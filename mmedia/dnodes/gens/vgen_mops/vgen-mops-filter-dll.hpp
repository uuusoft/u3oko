#pragma once
/**
\file       vgen-mops-filter-dll.hpp
\date       01.10.2016
\author     Erashov Anton erashov2026@proton.me
\brief      Объявление фильтра морфологических операций (МО)
*/

namespace dnodes::gens::vgen_mops
{
/// Фильтр морфологических операций над изображением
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

  lib::MopsImpl impl_;   //< Реализация операций
};
}   // namespace dnodes::gens::vgen_mops
