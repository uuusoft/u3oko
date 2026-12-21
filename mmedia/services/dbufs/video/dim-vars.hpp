#pragma once
/**
\file       dim-vars.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/

namespace services::dbufs::video
{
/// Перечисление типов переменных, описывающих геометрию буфера с данными
enum class Dims : std::uint32_t
{
  stride    = 0x00,   //< Шаг строки буфера в байтах
  width     = 0x01,   //< Размер ширины буфера в пикселях
  height    = 0x02,   //< Размер высоты буфера в пикселях
  max_bound = 0x04,   //< Максимальное значение данного типа для определения массивов
  unknown   = 0xFF    //< Не определенно для общности
};

/// Тип для хранения геометрических параметров буфера
class DimVars final
{
  public:
  //  ext types
  using dim_type  = std::uint32_t;
  using dims_type = ::libs::utility::utils::ValuesStorage< Dims, std::uint32_t, Dims::max_bound, 0U >;

  DimVars ()
  {
    reset ();
  }

  explicit DimVars (const dims_type& _vals) :
    vals_ (_vals)
  {
  }

  auto
  operator[] (const Dims& indx) -> dim_type&
  {
    return vals_[indx];
  }

  auto
  operator[] (const Dims& indx) const -> const dim_type&
  {
    return vals_[indx];
  }

  auto
  reset () -> void
  {
    vals_.fill (0);
  }

  private:
  dims_type vals_;
};
}   // namespace services::dbufs::video
