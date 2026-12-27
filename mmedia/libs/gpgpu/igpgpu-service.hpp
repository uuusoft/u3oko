#pragma once
/**
\file       igpgpu-service.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Объявление интерфейса ядра по обработки данных
*/

namespace libs::gpgpu
{
class IGPGPUService
{
  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (IGPGPUService)
  U3_ADD_DELETE_MOVE_COPY (IGPGPUService)
  using sync_type                = std::mutex;
  using lock_type                = std::scoped_lock< sync_type >;
  using use_gpu_func_type        = std::function< auto(IGPGPUService::raw_ptr)->void >;
  using comp_shader_storage_type = std::vector< std::uint32_t >;

  virtual ~IGPGPUService () = default;

  // EAI-REFACT-DEV return value
#if (U3_ENABLED_VULKAN_SUPPORT)
  auto
  impl () -> std::weak_ptr< kp::Manager >
  {
    return impl_int ();
  }
#endif

  auto
  use (const use_gpu_func_type& func) -> void
  {
    lock_type lock { mtx_ };
    use_int (func);
  }

  auto
  get_comp_shader (std::string_view id) const -> const comp_shader_storage_type&
  {
    return get_comp_shader_int (id);
  }


  protected:
  /// Закрытый конструктор, т.к. это базовый класс и его экземпляры не могут существовать
  IGPGPUService () = default;

  private:
  //  IGPGPUService interface
#if (U3_ENABLED_VULKAN_SUPPORT)
  virtual auto impl_int () -> std::weak_ptr< kp::Manager > = 0;
#endif
  virtual auto use_int (const use_gpu_func_type&) -> void                                      = 0;
  virtual auto get_comp_shader_int (std::string_view) const -> const comp_shader_storage_type& = 0;

  sync_type mtx_;   //<
};
}   // namespace libs::gpgpu
