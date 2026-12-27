#pragma once
/**
\file       vulkan-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       21.12.2026
*/

#if (U3_ENABLED_VULKAN_SUPPORT)

namespace libs::gpgpu::impls::vulkan
{
class GPGPUService : public IGPGPUService
{
  public:
  // ext types
  using comp_shaders_storage_type = ::boost::unordered_flat_map< std::string, comp_shader_storage_type, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> >;

  GPGPUService ();
  ~GPGPUService () override;

  private:
  // IGPGPUService overrides
  auto impl_int () -> std::weak_ptr< kp::Manager > override;
  auto use_int (const use_gpu_func_type&) -> void override;
  auto get_comp_shader_int (std::string_view) const -> const comp_shader_storage_type& override;

  std::shared_ptr< kp::Manager >  impl_;           //<
  const comp_shaders_storage_type comp_shaders_;   //<
};
}   // namespace libs::gpgpu::impls::vulkan

#endif
