#pragma once
/**
\file       hioptim.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::optim::io
{
/// Структура для хранения параметров и функции алгоритма для работы в рабочем потоке
class hioptim final
{
  public:
  //  ext types
  using func_type = std::atomic< ::libs::optim::io::mtcall_func >;

  explicit hioptim (
    func_type*    pfunct        = nullptr,
    std::uint32_t block_align_x = 1,
    std::uint32_t block_align_y = 1) :

    pfunc_ (pfunct),
    block_align_x_ (block_align_x),
    block_align_y_ (block_align_y)
  {
  }

  ~hioptim () = default;

  auto
  self_test () const -> bool
  {
    return pfunc_ ? true : false;
  }

  auto
  get () const -> ::libs::optim::io::mtcall_func
  {
    ::libs::utility::checks::throw_if (false == self_test ());
    const ::libs::optim::io::mtcall_func ret { pfunc_->load () };
    return ret;
  }

  auto
  set (::libs::optim::io::mtcall_func pfunct) -> void
  {
    ::libs::utility::checks::throw_if (false == self_test ());
    pfunc_->store (pfunct);
  }

  auto
  set_algoritm_name (const std::string& id) -> void
  {
    ::libs::utility::checks::throw_if (id.empty ());
    id_func_ = id;
  }

  auto
  get_algoritm_name () const -> std::string
  {
    ::libs::utility::checks::throw_if (id_func_.empty ());
    return id_func_;
  }

  auto
  get_block_align_x () const -> std::uint32_t
  {
    return block_align_x_;
  }

  auto
  set_block_align_x (std::uint32_t val) -> void
  {
    block_align_x_ = val;
  }

  auto
  get_block_align_y () const -> std::uint32_t
  {
    return block_align_y_;
  }

  auto
  set_block_align_y (std::uint32_t val) -> void
  {
    block_align_y_ = val;
  }

  private:
  func_type*    pfunc_ { nullptr };           //< Указатель на функцию
  std::uint32_t block_align_x_ { 1 };         //< Выравнение блока по оси X
  std::uint32_t block_align_y_ { 1 };         //< Выравнение блока по оси Y
  std::string   id_func_ { "unknown alg" };   //< Текстовый идентификатор алгоритма функции
};
}   // namespace libs::optim::io
