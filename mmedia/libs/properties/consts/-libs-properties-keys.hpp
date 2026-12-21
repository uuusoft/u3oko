#pragma once
/**
\file       -libs-properties-keys.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Текстовые идентификаторы свойств (доступные в пределха всей системы)
*/

namespace libs::properties::consts::keys
{
using key_type            = std::string_view;
using persistent_key_type = std::string;

inline constexpr std::string_view general { "properties-general-os" };     //< Идентификатор свойств ОС
inline constexpr std::string_view specific { "properties-specific-os" };   //< Идентификатор свойств ОС специфичных для каждой из них
inline constexpr std::string_view connects { "properties-connects" };      //< Идентификатор свойств связей между подсистемами
inline constexpr std::string_view demons { "properties-demons" };          //< Идентификатор свойств интерфейсов различных сервисов (памяти, оптимизации etc)
}   // namespace libs::properties::consts::keys
