#pragma once
/**
\file       igpgpu-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::dgpgpu::impl
{
#if 0  
/// Реализация модуля по работе с различными оптимизированнами версиями алгоритмов обработки данных
class IGPGPUImpl final : public ::libs::gpgpu::IGPGPUService
{
  public:
  //  ext types
  // using idgpgpu2funcs_type = boost::unordered_flat_map< std::string, IOptimAlg::ptr, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> >;
  using sync_type = std::mutex;
  using lock_type = std::scoped_lock< sync_type >;

  IGPGPUImpl ();
  virtual ~IGPGPUImpl () = default;

  //  ::libs::gpgpu::io::IGPGPU overrides
  // auto get (const ::libs::gpgpu::io::qgpgpu&) -> ::libs::gpgpu::io::higpgpu override;
  // auto sync_impl (const ::libs::gpgpu::io::TInit&) -> void override;

  private:
  // IGPGPUService overrides
   auto impl_int () -> std::weak_ptr< kp::Manager > override;
#  if 0  
  auto construct () -> void;

  template< typename TTAlg >
  auto
  add_alg () -> void
  {
    const auto& key { TTAlg::val_key };
    ::libs::utility::checks::throw_if (algs_.end () != algs_.find (key));
    algs_.insert (idgpgpu2funcs_type::value_type (key, std::make_shared< TTAlg > ()));
  }

  sync_type          mtx_;    //<
  idgpgpu2funcs_type algs_;   //< массив для быстрого поиска алгоритма по строке
#  endif
};
#endif
}   // namespace services::dgpgpu::impl
