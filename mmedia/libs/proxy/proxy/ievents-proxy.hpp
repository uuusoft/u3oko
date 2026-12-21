#pragma once
/**
\file       ievents-proxy.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::proxy
{
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_devents () -> ::libs::events::io::IEvents::raw_ptr;
/// Тип для доступа к реализации интерфейса для хранения событий системы
/// Реализован через шаблон проектирования "одиночка в строго смысле слова в пределах процесса"
using IEventsProxy = ServiceProxy< ::libs::events::io::IEvents, create_impl_vdd_devents >;
}   // namespace libs::proxy
