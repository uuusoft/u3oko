/**
\file       dct8x8-impl-sse.cpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../-codec-funcs-includes-int.hpp"
#include "dct8x8-impls.hpp"

#if 0
#  ifdef U3_CPU_X86

namespace dnodes::codecs::dct
{
auto
FDCTransform8x8SSE (std::int16_t* codec_block) -> void
{
  ::libs::utility::checks::throw_exception ("failed");
  return FDCTransform8x8MMX (codec_block);
}


auto
IDCTransform8x8SSE (std::int16_t* codec_block) -> void
{
  ::libs::utility::checks::throw_exception ("failed");
  return IDCTransform8x8MMX (codec_block);
}
}   // namespace dnodes::codecs::dct

#  endif
#endif
