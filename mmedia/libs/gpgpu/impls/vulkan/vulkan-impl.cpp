/**
\file       vulkan-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       21.12.2026
*/
#include "../../-libs-gpgpu-includes-int.hpp"
#include "vulkan-impl.hpp"

#if (U3_ENABLED_VULKAN_SUPPORT)

namespace libs::gpgpu::impls::vulkan
{
GPGPUService::comp_shaders_storage_type
make_comp_shaders ()
{
  return {
    { ::services::doptim::impl::algs::CAddConstAlg::val_key,
      ::libs::gpgpu::impls::vulkan::helpers::compileGlslToSpirv (::libs::gpgpu::glsl::add_const) },
    { ::services::doptim::impl::algs::CGraduent1Alg::val_key,
      ::libs::gpgpu::impls::vulkan::helpers::compileGlslToSpirv (::libs::gpgpu::glsl::graduent1) }
  };
}


GPGPUService::GPGPUService () :
  comp_shaders_ (make_comp_shaders ())
{
  glslang::InitializeProcess ();
  impl_ = std::make_shared< kp::Manager > ();
}


GPGPUService::~GPGPUService ()
{
  glslang::FinalizeProcess ();

  ::libs::utility::checks::test (
    impl_.use_count () <= 0,
    U3_FORMAT ("exist count:{} ptrs to gpgpu implementation", impl_.use_count ()));
}


auto
GPGPUService::impl_int () -> std::weak_ptr< kp::Manager >
{
  return impl_;
}


auto
GPGPUService::use_int (const use_gpu_func_type& func) -> void
{
  func (this);
}


auto
GPGPUService::get_comp_shader_int (std::string_view id) const -> const comp_shader_storage_type&
{
  auto fngr { comp_shaders_.find (id) };
  if (fngr == comp_shaders_.end ())
  {
    U3_XLOG_ERROR ("unknown shader:{} => skip", id);
    fngr = comp_shaders_.find (::services::doptim::impl::algs::SkipAlg::val_key);
  }
  return fngr->second;
}
}   // namespace libs::gpgpu::impls::vulkan

#endif
