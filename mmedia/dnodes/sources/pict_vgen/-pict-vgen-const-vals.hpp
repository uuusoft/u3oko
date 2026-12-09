#pragma once
/**
\file       -pict-vgen-const-vals.hpp
\author     Erashov Anton erashov2026@proton.me
\date       05.08.2024
*/

namespace dnodes::sources::pict_vgen::consts
{
// максимальное количество циклов без отображения которое изображение будет храниться в памяти
// влияет на размер кеша 100 изображений в памяти это примерно 100 МБ
inline constexpr std::int32_t max_count_cycle_store_image { 100 };
}   // namespace dnodes::sources::pict_vgen::consts

namespace dnodes::sources::pict_vgen::consts::param_keys
{
inline constexpr std::string_view picter_folder { "dnodes::sources::pict_vgen::picter_folder" };
inline constexpr std::string_view scroll_speed { "dnodes::sources::pict_vgen::scroll_speed" };
inline constexpr std::string_view image2frame { "dnodes::sources::pict_vgen::image2frame" };
}   // namespace dnodes::sources::pict_vgen::consts::param_keys
