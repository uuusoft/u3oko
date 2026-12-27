#pragma once
/**
\file       empty-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       21.12.2026
*/

namespace libs::gpgpu::impls::empty
{
class GPGPUService : public IGPGPUService
{
  public:
  GPGPUService () = default;

  ~GPGPUService () override
  {
  }


  private:
  // IGPGPUService overrides
#if (U3_ENABLED_VULKAN_SUPPORT)
  auto
  impl_int () -> std::weak_ptr< kp::Manager > override
  {
    return std::weak_ptr< kp::Manager > {};
  }
#endif

  auto
  use_int (const use_gpu_func_type&) -> void override
  {
  }

  auto
  get_comp_shader_int (std::string_view) const -> const comp_shader_storage_type& override
  {
    static const comp_shader_storage_type ret {};
    return ret;
  }
};
}   // namespace libs::gpgpu::impls::empty
