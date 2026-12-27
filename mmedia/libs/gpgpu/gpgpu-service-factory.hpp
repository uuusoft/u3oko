#pragma once
/**
\file       gpgpu-service-factory.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Объявление интерфейса ядра по обработки данных
*/
#include "impls/empty/empty-impl.hpp"
#include "impls/vulkan/vulkan-impl.hpp"

namespace libs::gpgpu
{
class GPGPUServiceFactory final
{
  public:
  // ext types
  U3_ADD_DELETE_MOVE_COPY (GPGPUServiceFactory)

  inline static auto
  impl () -> IGPGPUService::ptr
  {
#if (U3_ENABLED_VULKAN_SUPPORT)
    return std::make_shared< impls::vulkan::GPGPUService > ();
#else
    return std::make_shared< impls::empty::GPGPUService > ();
#endif
  }

  private:
  /// Закрытый конструктор, т.к. его экземпляры не могут существовать
  GPGPUServiceFactory () = default;
};
}   // namespace libs::gpgpu
