#pragma once
/**
\file       get-buf-as-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
\brief      Файл вспомогательных функций по работы с буфером памяти, опирающихся на интерфейс IBlockMem
*/

namespace services::mems::helpers
{
template< typename TType >
auto
get_as (syn::IBlockMem::raw_ptr obj) -> TType*
{
  return ::libs::utility::casts::reinterpret_cast_helper< TType* > (obj->get ());
}


template< typename TType >
auto
get_as (syn::IBlockMem::craw_ptr obj) -> const TType*
{
  return ::libs::utility::casts::reinterpret_cast_helper< const TType* > (obj->get ());
}
}   // namespace services::mems::helpers
