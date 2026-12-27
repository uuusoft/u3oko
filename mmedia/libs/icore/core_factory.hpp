#pragma once
/**
\file       core_factory.hpp
\author     Erashov Anton erashov2026@proton.me
\date       22.12.2016
*/

namespace libs::icore
{
/// Функция создания реализации ядра. Пока только одна локальная версия
/// \return   объект, при успехе
inline ::libs::core::ICore::ptr
create ()
{
#if (U3_COMMERCIAL_PART == 1)
  return ::libs::core::ICore::ptr (new ::libs::icore::impl::base::Core);
#else
  return ::libs::core::ICore::ptr (new ::libs::icore::impl::test::Core);
#endif
}
}   // namespace libs::icore
