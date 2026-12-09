#pragma once
/**
\file       -core-const-vals.hpp
\author     Erashov Anton erashov2026@proton.me
\date       23.02.2022
*/

namespace libs::core::consts::folders
{
/// зарезервированное имя каталога с простейшим графом обработки данных для опроса устройств при запуске
inline constexpr std::string_view startup_data_graph { "internal+info_functions+0" };
}   // namespace libs::core::consts::folders
