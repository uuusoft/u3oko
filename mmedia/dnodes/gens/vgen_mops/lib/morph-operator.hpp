#pragma once
/**
\file       morph-operator.hpp
\author     Erashov Anton erashov2026@proton.me
\date       16.07.2018
*/

namespace dnodes::gens::vgen_mops::lib::helpers
{
/// Вспомогательный объект для вычисления МО
class MorphOperator final
{
  public:
  MorphOperator ()  = default;
  ~MorphOperator () = default;

  U3_ADD_DELETE_MOVE_COPY (MorphOperator)

  auto init () -> void;
  auto set_transform_info (syn::TransformInfo*) -> void;

  auto applay_operation2buf (
    const syn::NodeId&,
    const syn::MorphOperationParams&,
    ::libs::bufs::Bufs*,
    ::services::dbufs::video::IVideoBuf*) -> void;

  private:
  /// Функция реализации операции эрозии над буфером
  /// \param[in]  op параметры операции
  /// \param[in]  pbuf  буфер источник
  /// \param[out] pdst   буфер назначения
  auto erosion_buf (
    const syn::NodeId&,
    const syn::MorphOperationParams&,
    ::libs::bufs::Bufs*,
    ::services::dbufs::video::IVideoBuf*) -> void;

  /// Функция подготовки параметров для МО erosion
  /// \param[in]    size_spot  размер пятна операции
  /// \param[out ]  cinfo      параметры функции
  /// \param[out ]  tfunc     возвращаемая функция
  auto fill_koeffs_for_erosion_operation (
    const std::int16_t,
    ::libs::optim::io::MCallInfo&,
    ::libs::optim::mcalls::MTFuncInfo&) -> void;

  /// Функция реализации операции дилатации над буфером
  /// \param[in]  op параметры операции
  /// \param[in]  pbuf  буфер источник
  /// \param[out] pdst   буфер назначения
  auto dilation_buf (
    const syn::NodeId&,
    const syn::MorphOperationParams&,
    ::libs::bufs::Bufs*,
    ::services::dbufs::video::IVideoBuf*) -> void;

  /// Функция подготовки параметров для МО dilation
  /// \param[in]    size_spot  размер пятна операции
  /// \param[out ]  cinfo    параметры функции
  /// \param[out ]  tfunc   возвращаемая функция
  auto fill_koeffs_for_dilation_operation (
    const std::int16_t,
    ::libs::optim::io::MCallInfo&,
    ::libs::optim::mcalls::MTFuncInfo&) -> void;

  syn::IMCaller::ptr         pthreads_ { nullptr };    //< Указатель на пул потоков для вычисления МО
  ::libs::optim::io::hioptim conv_mod_3x3_;            //< Функция свертки 3х3
  ::libs::optim::io::hioptim conv_mod_5x5_;            //< Функция свертки 5х5
  ::libs::optim::io::hioptim conv_mod_7x7_;            //< Функция свертки 7х7
  ::libs::optim::io::hioptim conv_mod_9x9_;            //< Функция свертки 9х9
  ::libs::optim::io::hioptim conv_mod_11x11_;          //< Функция свертки 11х11
  syn::TransformInfo*        transinfo_ { nullptr };   //< Указатель на текущий параметр при вызове функции transform
};
}   // namespace dnodes::gens::vgen_mops::lib::helpers
