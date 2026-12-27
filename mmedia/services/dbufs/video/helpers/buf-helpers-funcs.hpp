#pragma once
/**
\file       buf-helpers-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace services::dbufs::video::helpers
{
auto buf_dimension_equal (const IVideoBuf&, const IVideoBuf&) -> bool;
auto replace_buf_params (IVideoBuf&, IVideoBuf::dim_type, IVideoBuf::dim_type) -> void;
auto swap_buf_data_by_rows (IVideoBuf::raw_ptr) -> void;

/// Функция синхронизирует окаймление буфера с его содержимым
/// \param[in,out]  buf буфер, выделенный с учетом поддержки операции "свертка"
/// \return         true при успехе
auto fill_edges (IVideoBuf::raw_ptr) -> void;

/// Вспомогательная функция сброса-отчистки "краев" изображения в 0
/// \param[in]  buf буфер, края которого сбрасываются
auto reset_edges (IVideoBuf::raw_ptr) -> void;
}   // namespace services::dbufs::video::helpers
