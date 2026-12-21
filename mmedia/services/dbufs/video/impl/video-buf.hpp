#pragma once
/**
\file       video-buf.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2016
\brief      Объявление реализации буфера под видео
*/

namespace services::dbufs::video::impl
{
/// Реализация интерфейса для управления буфера с видео данными
class VideoBuf final : public IVideoBuf
{
  friend class services::dbufs::allocator::BufAllocator;

  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (VideoBuf)

  virtual ~VideoBuf () = default;

  private:
  /// Скрытый конструктор, т.к возможность конструирования объектов данного класса есть только у services::dbufs::allocator::CObj
  explicit VideoBuf ();

  //  IVideoBuf overrides
  auto set_format_int (const libs::utility::uids::minor::id_val&) -> void override;
  auto get_format_int () const -> libs::utility::uids::minor::id_val override;
  auto set_dim_var_int (const Dims&, dim_type) -> void override;
  auto get_dim_var_int (const Dims&) const -> dim_type override;
  auto get_dim_vars_int () const -> const DimVars& override;
  auto set_flag_int (const BufFlags&, bool) -> void override;
  auto get_flag_int (const BufFlags&) const -> bool override;
  auto buf_alloc_int (const AllocParams&) -> void override;
  auto clone_int (IBuf::craw_ptr, float) -> void override;
  auto swap_int (IBuf&) -> void override;
  auto flush_int () -> void override;
  auto check_int (const check_func_type&) const -> bool override;

  AllocParams params_;   //< Параметры, которые использовались при выделении буфера
};
}   // namespace services::dbufs::video::impl
