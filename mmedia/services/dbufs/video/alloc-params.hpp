#pragma once
/**
\file       alloc-params.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace services::dbufs::video
{
/// Структура для группировки параметров вызова по перераспределению памяти буфера
struct AllocParams {
  // ext types
  using dim_type   = ::services::dbufs::video::DimVars::dim_type;                                           //< REFACT
  using flags_type = ::libs::utility::utils::ValuesStorage< BufFlags, bool, BufFlags::max_bound, false >;   //<

  AllocParams () = default;

  explicit AllocParams (
    const dim_type&,
    const dim_type&,
    const dim_type&,
    const syn::id_val&,
    const DimChecks& = DimChecks::enable,
    const Subs&      = Subs::sub_444);

  explicit AllocParams (
    const DimVars&,
    const syn::id_val&,
    const DimChecks& = DimChecks::enable,
    const Subs&      = Subs::sub_444);

  /// Конструктор для создания буфера под сжатые данные
  explicit AllocParams (
    const dim_type&,
    const dim_type&,
    const syn::id_val&,
    const dim_type&);

  explicit AllocParams (const dim_type&);

  /// Функция проверки корректности параметров вызова
  /// \return   true, если параметры консистентны
  auto check_alloc_info () const -> bool;

  /// Функция сброса параметров в начальное состояние,
  /// например для повторного использования или для синхронизации состояния с владельцем при использовании в композиции
  auto reset () -> void;

  /// Функция быстрого обмена полями между двумя объектами типа
  /// \param[in, out] src  второй объект обмена
  auto swap (AllocParams&) -> void;

  DimVars     geom_dims_;                                                  //< Размерности буфера
  flags_type  flags_;                                                      //< Признаки, общие для буфера в целом
  syn::id_val minor_ { syn::id_val::device_specific };                     //< Формат пикселей буфера
  dim_type    force_size_ { 0 };                                           //< Размер буфера в байтах, когда его нельзя вычислить от minor_ и прочего
  DimChecks   check_dims_ { services::dbufs::video::DimChecks::enable };   //< Требование проверки размеров при выделении буфера. Т.к. в некоторых случаях (операция свертка), размеры могут превышать явно указанные
  Subs        subsample_ { Subs::sub_444 };                                //<
};
}   // namespace services::dbufs::video
