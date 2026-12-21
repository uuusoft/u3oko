#pragma once
/**
\file	dct8x8-impls.hpp
\date	23.03.2016
\author Erashov Anton erashov2026@proton.me
*/
#include "../../-codec-funcs-const-vals.hpp"

#if 0
namespace dnodes::codecs::dct
{
// using unif_dct_func_type = auto (*) (std::int16_t*) -> void;
// auto FDCTransform8x8MMX (std::int16_t*) -> void;
// auto IDCTransform8x8MMX (std::int16_t*) -> void;

// auto FDCTransform8x8SSE (std::int16_t*) -> void;
// auto IDCTransform8x8SSE (std::int16_t*) -> void;

auto fdct_8x8_sse2 (std::int16_t*) -> void;
auto idct_8x8_sse2 (std::int16_t*) -> void;
}   // namespace dnodes::codecs::dct
#endif
