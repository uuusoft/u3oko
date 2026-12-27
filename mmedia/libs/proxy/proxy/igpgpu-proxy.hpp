#pragma once
/**
\file       igpgpu-proxy.hpp
\author     Erashov Anton erashov2026@proton.me
\date       20.12.2026
*/

namespace libs::proxy
{
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_dgpgpu () -> ::libs::gpgpu::IGPGPUService::raw_ptr;
/// Тип для доступа к реализации интерфейса по управлению оптимизированными алгоритмами
/// Реализован через шаблон проектирования "одиночка в строго смысле слова в пределах процесса"
using IGPGPUProxy = ServiceProxy< ::libs::gpgpu::IGPGPUService, create_impl_vdd_dgpgpu >;
}   // namespace libs::proxy
