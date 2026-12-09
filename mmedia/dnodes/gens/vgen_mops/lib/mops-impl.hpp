#pragma once
/**
\file       mops-impl.hpp
\date       01.10.2016
\author     Erashov Anton erashov2026@proton.me
\brief      Объявление фильтра морфологических операций (МО)
*/

namespace dnodes::gens::vgen_mops::lib
{
/// Релизация алогритма морфологических операций над изображением
class MopsImpl final
{
  public:
  MopsImpl ()  = default;
  ~MopsImpl () = default;

  auto init () -> void;
  auto set_props (syn::VideoMorphologyProp::craw_ptr) -> void;
  auto set_transform_info (syn::TransformInfo*) -> void;
  auto itransform (const syn::NodeId&, ::libs::bufs::Bufs&) -> void;
  auto alloc_bufs () -> void;

  /// Реализация впомогательной функции бинаризации изображения
  /// Не является МО, но требуется для реализации МО через свертку
  auto bin_buf (
    const syn::NodeId&,
    const syn::MorphBuffInfo&,
    const std::int16_t,
    const std::int16_t,
    syn::IVideoBuf*) -> void;

  private:
  syn::VideoMorphologyProp::craw_ptr   props_ { nullptr };       //< Свойства морфологических операций, загруженных из xml
  helpers::MorphOperator               morph_helper_;            //< Вспомогательный объект, для реализации функционала МО, т.к возможно он будет использован в ряде лругих фильтров
  ::libs::optim::io::hioptim           cmp_get_const_;           //< Функция сравнения для бинаризации изображения (подготовка буфера к МО через свертку)
  ::libs::optim::mcalls::IMCaller::ptr pthreads_;                //< Пул потоков для обработки данных
  syn::TransformInfo*                  transinfo_ { nullptr };   //< Указатель на текущий параметр при вызове функции transform
};
}   // namespace dnodes::gens::vgen_mops::lib
