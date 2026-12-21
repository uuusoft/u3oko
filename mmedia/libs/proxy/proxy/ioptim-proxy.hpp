#pragma once
/**
\file       ioptim-proxy.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::proxy
{
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_doptim () -> ::libs::optim::io::IOptim::raw_ptr;
/// Тип для доступа к реализации интерфейса по управлению оптимизированными алгоритмами
/// Реализован через шаблон проектирования "одиночка в строго смысле слова в пределах процесса"
using IOptimProxy = ServiceProxy< ::libs::optim::io::IOptim, create_impl_vdd_doptim >;
}   // namespace libs::proxy
