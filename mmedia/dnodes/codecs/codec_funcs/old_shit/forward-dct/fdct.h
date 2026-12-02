#pragma once
/**
\file		\fdct.h
\date		.03.2016
\author     Erashov Anton erashov2026@proton.me
\brief		Function FDCT coding
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-codec-funcs-const-vals.hpp"

namespace dnodes::codecs::dct
{
void fdct_mm32 (short *blk);
void idct_mm32 (short *blk);
bool jpeg_fdct_float (float *data);
}   // namespace dnodes::codecs::dct
