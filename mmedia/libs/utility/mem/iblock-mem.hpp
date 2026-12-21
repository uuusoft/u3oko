#pragma once
/**
\file       iblock-mem.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Файл интерфейса для выделения выровненных блоков памяти
*/

namespace libs::utility::mem::consts
{
inline constexpr std::uint8_t  filling { 0 };                           //< Значение для заполнения памяти по умолчанию
inline constexpr std::uint64_t max_block_size { 1024 * 1024 * 1024 };   //< эвристика
}   // namespace libs::utility::mem::consts


namespace libs::utility::mem
{
/// Интерфейс управления блоком памяти
class IBlockMem
{
  public:
  //  ext types
  using size_type = std::uint64_t;

  U3_ADD_POINTERS_TO_SELF (IBlockMem)
  U3_ADD_DELETE_MOVE_COPY (IBlockMem)

  virtual ~IBlockMem () = default;

  auto
  get () -> std::uint8_t*
  {
    const auto ret = get_int ();
    return ret;
  }

  auto
  get () const -> const std::uint8_t*
  {
    const auto ret = get_int ();
    return ret;
  }

  auto
  get_capacity () const -> IBlockMem::size_type
  {
    auto ret = get_capacity_int ();
    ::libs::utility::checks::test (ret <= consts::max_block_size, U3_FORMAT ("unusual block size {} {}", ret, consts::max_block_size));
    return ret;
  }

  auto
  get_size () const -> IBlockMem::size_type
  {
    const auto ret = get_size_int ();
    ::libs::utility::checks::throw_if (ret > get_capacity_int (), U3_FORMAT ("capacity:{} size:{}", get_capacity_int (), ret));
    return ret;
  }

  auto
  set_size (const size_type& size) -> void
  {
    ::libs::utility::checks::throw_if (size > get_capacity_int (), U3_FORMAT ("capacity:{} size:{}", get_capacity_int (), size));
    set_size_int (size);
  }

  auto
  resize (const size_type& size) -> void
  {
    resize_int (size);
    ::libs::utility::checks::throw_if (get_capacity_int () < size, U3_FORMAT ("capacity:{} size:{}", get_capacity_int (), size));
  }

  protected:
  IBlockMem () = default;

  private:
  // IBlockMem itnterface
  virtual auto get_int () -> std::uint8_t*                       = 0;
  virtual auto get_int () const -> const std::uint8_t*           = 0;
  virtual auto get_capacity_int () const -> IBlockMem::size_type = 0;
  virtual auto get_size_int () const -> IBlockMem::size_type     = 0;
  virtual auto set_size_int (IBlockMem::size_type) -> void       = 0;
  virtual auto resize_int (IBlockMem::size_type) -> void         = 0;
};
}   // namespace libs::utility::mem
