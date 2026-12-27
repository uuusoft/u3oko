#pragma once
/**
\file       ibuf.hpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/

namespace services::dbufs
{
/// Базовый интерфейс хранения буфера в памяти под кадр (звук/видео)
class IBuf
{
  public:
  //  ext types
  using mem_var_type = std::uint64_t;

  U3_ADD_POINTERS_TO_SELF (IBuf)
  U3_ADD_DELETE_MOVE_COPY (IBuf)

  virtual ~IBuf () = default;

  auto set_mem_var (const MemVars&, const mem_var_type&) -> void;
  auto operator[] (const MemVars&) const -> mem_var_type;
  auto clone (IBuf::ptr&, float) -> void;
  auto clone (IBuf::craw_ptr, float) -> void;
  auto swap (IBuf&) -> void;
  auto get_buf () -> std::uint8_t*;
  auto get_cbuf () const -> const std::uint8_t*;

  protected:
  IBuf () = default;

  private:
  //  IBuf interface
  virtual auto set_mem_var_int (const MemVars&, mem_var_type) -> void = 0;
  virtual auto get_mem_var_int (const MemVars&) const -> mem_var_type = 0;
  virtual auto get_buf_int () -> std::uint8_t*                        = 0;
  virtual auto get_cbuf_int () const -> const std::uint8_t*           = 0;
  virtual auto clone_int (IBuf::craw_ptr, float) -> void              = 0;
  virtual auto swap_int (IBuf&) -> void                               = 0;
};
}   // namespace services::dbufs
