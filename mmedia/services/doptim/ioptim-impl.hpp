#pragma once
/**
\file       ioptim-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::doptim::impl
{
/// Реализация модуля по работе с различными оптимизированнами версиями алгоритмов обработки данных
class IOptimImpl final : public ::libs::optim::io::IOptim
{
  public:
  //  ext types
  using idoptim2funcs_type = boost::unordered_flat_map< std::string, IOptimAlg::ptr, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> >;
  using sync_type          = std::mutex;
  using lock_type          = std::scoped_lock< sync_type >;

  IOptimImpl ();
  virtual ~IOptimImpl () = default;

  //  ::libs::optim::io::IOptim overrides
  auto get (const ::libs::optim::io::qoptim&) -> ::libs::optim::io::hioptim override;
  auto sync_impl (const ::libs::optim::io::TInit&) -> void override;

  private:
  auto construct () -> void;

  template< typename TTAlg >
  auto
  add_alg () -> void
  {
    const auto& key { TTAlg::val_key };
    ::libs::utility::checks::throw_if (algs_.end () != algs_.find (key));
    algs_.insert (idoptim2funcs_type::value_type (key, std::make_shared< TTAlg > ()));
  }

  sync_type          mtx_;    //<
  idoptim2funcs_type algs_;   //< массив для быстрого поиска алгоритма по строке
};
}   // namespace services::doptim::impl
