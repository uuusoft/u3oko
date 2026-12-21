/**
\file       dct8x8-impl-sse2.cpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../../-codec-funcs-includes-int.hpp"
#include "dct8x8-impls.hpp"

#if 0
#  ifdef U3_CPU_X86

namespace dnodes::codecs::dct
{
// Fixed-point constants scaled by 2^13 (8192)
#    define FIX_0_382683433 3135    // cos(6*pi/16)
#    define FIX_0_541196100 4433    // sqrt(2)*cos(6*pi/16)
#    define FIX_0_707106781 5793    // 1/sqrt(2)
#    define FIX_1_306562965 10703   // sqrt(2)*cos(2*pi/16)

// Transposes an 8x8 matrix of 16-bit integers held in 8 __m128i registers
static inline void
transpose_8x8_epi16 (__m128i &r0, __m128i &r1, __m128i &r2, __m128i &r3, __m128i &r4, __m128i &r5, __m128i &r6, __m128i &r7)
{
  __m128i t0 = _mm_unpacklo_epi16 (r0, r1);
  __m128i t1 = _mm_unpackhi_epi16 (r0, r1);
  __m128i t2 = _mm_unpacklo_epi16 (r2, r3);
  __m128i t3 = _mm_unpackhi_epi16 (r2, r3);
  __m128i t4 = _mm_unpacklo_epi16 (r4, r5);
  __m128i t5 = _mm_unpackhi_epi16 (r4, r5);
  __m128i t6 = _mm_unpacklo_epi16 (r6, r7);
  __m128i t7 = _mm_unpackhi_epi16 (r6, r7);

  __m128i u0 = _mm_unpacklo_epi32 (t0, t2);
  __m128i u1 = _mm_unpackhi_epi32 (t0, t2);
  __m128i u2 = _mm_unpacklo_epi32 (t1, t3);
  __m128i u3 = _mm_unpackhi_epi32 (t1, t3);
  __m128i u4 = _mm_unpacklo_epi32 (t4, t6);
  __m128i u5 = _mm_unpackhi_epi32 (t4, t6);
  __m128i u6 = _mm_unpacklo_epi32 (t5, t7);
  __m128i u7 = _mm_unpackhi_epi32 (t5, t7);

  r0 = _mm_unpacklo_epi64 (u0, u4);
  r1 = _mm_unpackhi_epi64 (u0, u4);
  r2 = _mm_unpacklo_epi64 (u1, u5);
  r3 = _mm_unpackhi_epi64 (u1, u5);
  r4 = _mm_unpacklo_epi64 (u2, u6);
  r5 = _mm_unpackhi_epi64 (u2, u6);
  r6 = _mm_unpacklo_epi64 (u3, u7);
  r7 = _mm_unpackhi_epi64 (u3, u7);
}

// Performs 1D AAN FDCT in parallel across 8 columns
static inline void
fdct_1d_sse2 (__m128i &r0, __m128i &r1, __m128i &r2, __m128i &r3, __m128i &r4, __m128i &r5, __m128i &r6, __m128i &r7)
{
  // Stage 1: Butterfly additions/subtractions
  __m128i tmp0 = _mm_add_epi16 (r0, r7);
  __m128i tmp7 = _mm_sub_epi16 (r0, r7);
  __m128i tmp1 = _mm_add_epi16 (r1, r6);
  __m128i tmp6 = _mm_sub_epi16 (r1, r6);
  __m128i tmp2 = _mm_add_epi16 (r2, r5);
  __m128i tmp5 = _mm_sub_epi16 (r2, r5);
  __m128i tmp3 = _mm_add_epi16 (r3, r4);
  __m128i tmp4 = _mm_sub_epi16 (r3, r4);

  // Even part
  __m128i tmp10 = _mm_add_epi16 (tmp0, tmp3);
  __m128i tmp13 = _mm_sub_epi16 (tmp0, tmp3);
  __m128i tmp11 = _mm_add_epi16 (tmp1, tmp2);
  __m128i tmp12 = _mm_sub_epi16 (tmp1, tmp2);

  r0 = _mm_add_epi16 (tmp10, tmp11);
  r4 = _mm_sub_epi16 (tmp10, tmp11);

  // Multiply by 1/sqrt(2) using fixed-point high multiply (shifted left by 3 for 2^16 alignment)
  const __m128i c707 = _mm_set1_epi16 (FIX_0_707106781 << 3);
  __m128i       z1   = _mm_mulhi_epi16 (_mm_add_epi16 (tmp12, tmp13), c707);
  r2                 = _mm_add_epi16 (tmp13, z1);
  r6                 = _mm_sub_epi16 (tmp13, z1);

  // Odd part
  tmp10 = _mm_add_epi16 (tmp4, tmp5);
  tmp11 = _mm_add_epi16 (tmp5, tmp6);
  tmp12 = _mm_add_epi16 (tmp6, tmp7);

  const __m128i c382  = _mm_set1_epi16 (FIX_0_382683433 << 3);
  const __m128i c541  = _mm_set1_epi16 (FIX_0_541196100 << 3);
  const __m128i c1306 = _mm_set1_epi16 (FIX_1_306562965 << 2);   // Scaled by 2^15 to fit int16_t

  __m128i z5 = _mm_mulhi_epi16 (_mm_sub_epi16 (tmp10, tmp12), c382);
  __m128i z2 = _mm_add_epi16 (_mm_mulhi_epi16 (tmp10, c541), z5);
  __m128i z4 = _mm_add_epi16 (_mm_slli_epi16 (_mm_mulhi_epi16 (tmp12, c1306), 1), z5);
  __m128i z3 = _mm_mulhi_epi16 (tmp11, c707);

  __m128i z11 = _mm_add_epi16 (tmp7, z3);
  __m128i z13 = _mm_sub_epi16 (tmp7, z3);

  r5 = _mm_add_epi16 (z13, z2);
  r3 = _mm_sub_epi16 (z13, z2);
  r1 = _mm_add_epi16 (z11, z4);
  r7 = _mm_sub_epi16 (z11, z4);
}

// Entry point: 16-byte aligned 8x8 int16_t block
void
fdct_8x8_sse2_impl (int16_t *block)
{
  __m128i r0 = _mm_load_si128 ((__m128i *) (block + 0));
  __m128i r1 = _mm_load_si128 ((__m128i *) (block + 8));
  __m128i r2 = _mm_load_si128 ((__m128i *) (block + 16));
  __m128i r3 = _mm_load_si128 ((__m128i *) (block + 24));
  __m128i r4 = _mm_load_si128 ((__m128i *) (block + 32));
  __m128i r5 = _mm_load_si128 ((__m128i *) (block + 40));
  __m128i r6 = _mm_load_si128 ((__m128i *) (block + 48));
  __m128i r7 = _mm_load_si128 ((__m128i *) (block + 56));

  // 1. Column pass
  fdct_1d_sse2 (r0, r1, r2, r3, r4, r5, r6, r7);

  // 2. Transpose 8x8
  transpose_8x8_epi16 (r0, r1, r2, r3, r4, r5, r6, r7);

  // 3. Row pass (now aligned as columns)
  fdct_1d_sse2 (r0, r1, r2, r3, r4, r5, r6, r7);

  // 4. Transpose back to original layout
  transpose_8x8_epi16 (r0, r1, r2, r3, r4, r5, r6, r7);

  _mm_store_si128 ((__m128i *) (block + 0), r0);
  _mm_store_si128 ((__m128i *) (block + 8), r1);
  _mm_store_si128 ((__m128i *) (block + 16), r2);
  _mm_store_si128 ((__m128i *) (block + 24), r3);
  _mm_store_si128 ((__m128i *) (block + 32), r4);
  _mm_store_si128 ((__m128i *) (block + 40), r5);
  _mm_store_si128 ((__m128i *) (block + 48), r6);
  _mm_store_si128 ((__m128i *) (block + 56), r7);
}


// Fixed-point constants scaled by 2^13 (8192)
// C_k = sqrt(2) * cos(k * pi / 16)
static constexpr int16_t W1 = 11363;   // sqrt(2) * cos(1*pi/16) * 8192
static constexpr int16_t W2 = 10703;   // sqrt(2) * cos(2*pi/16) * 8192
static constexpr int16_t W3 = 9633;    // sqrt(2) * cos(3*pi/16) * 8192
static constexpr int16_t W5 = 6436;    // sqrt(2) * cos(5*pi/16) * 8192
static constexpr int16_t W6 = 4433;    // sqrt(2) * cos(6*pi/16) * 8192
static constexpr int16_t W7 = 2260;    // sqrt(2) * cos(7*pi/16) * 8192

// Helper: Multiply two 16-bit signed vectors and keep high 16 bits with rounding
// Computes: (a * b + 4096) >> 13
static inline __m128i
mul_fixed (__m128i a, __m128i b)
{
  __m128i lo = _mm_mullo_epi16 (a, b);
  __m128i hi = _mm_mulhi_epi16 (a, b);
  // Reassemble 32-bit products, add rounding bias (1 << 12), and shift right by 13
  __m128i round = _mm_set1_epi32 (1 << 12);
  __m128i p0    = _mm_srai_epi32 (_mm_add_epi32 (_mm_unpacklo_epi16 (lo, hi), round), 13);
  __m128i p1    = _mm_srai_epi32 (_mm_add_epi32 (_mm_unpackhi_epi16 (lo, hi), round), 13);
  return _mm_packs_epi32 (p0, p1);
}

// In-register 8x8 transpose of 16-bit elements
static inline void
transpose_8x8 (__m128i &r0, __m128i &r1, __m128i &r2, __m128i &r3, __m128i &r4, __m128i &r5, __m128i &r6, __m128i &r7)
{
  // Stage 1: Interleave 16-bit elements
  __m128i t0 = _mm_unpacklo_epi16 (r0, r1);
  __m128i t1 = _mm_unpackhi_epi16 (r0, r1);
  __m128i t2 = _mm_unpacklo_epi16 (r2, r3);
  __m128i t3 = _mm_unpackhi_epi16 (r2, r3);
  __m128i t4 = _mm_unpacklo_epi16 (r4, r5);
  __m128i t5 = _mm_unpackhi_epi16 (r4, r5);
  __m128i t6 = _mm_unpacklo_epi16 (r6, r7);
  __m128i t7 = _mm_unpackhi_epi16 (r6, r7);

  // Stage 2: Interleave 32-bit elements
  __m128i s0 = _mm_unpacklo_epi32 (t0, t2);
  __m128i s1 = _mm_unpackhi_epi32 (t0, t2);
  __m128i s2 = _mm_unpacklo_epi32 (t1, t3);
  __m128i s3 = _mm_unpackhi_epi32 (t1, t3);
  __m128i s4 = _mm_unpacklo_epi32 (t4, t6);
  __m128i s5 = _mm_unpackhi_epi32 (t4, t6);
  __m128i s6 = _mm_unpacklo_epi32 (t5, t7);
  __m128i s7 = _mm_unpackhi_epi32 (t5, t7);

  // Stage 3: Interleave 64-bit elements
  r0 = _mm_unpacklo_epi64 (s0, s4);
  r1 = _mm_unpackhi_epi64 (s0, s4);
  r2 = _mm_unpacklo_epi64 (s1, s5);
  r3 = _mm_unpackhi_epi64 (s1, s5);
  r4 = _mm_unpacklo_epi64 (s2, s6);
  r5 = _mm_unpackhi_epi64 (s2, s6);
  r6 = _mm_unpacklo_epi64 (s3, s7);
  r7 = _mm_unpackhi_epi64 (s3, s7);
}

// 1D 8-point IDCT executed in parallel across 8 lanes (columns)
static inline void
idct_1d_8x (__m128i &x0, __m128i &x1, __m128i &x2, __m128i &x3, __m128i &x4, __m128i &x5, __m128i &x6, __m128i &x7)
{
  // Even part (x0, x2, x4, x6)
  __m128i e0 = _mm_add_epi16 (x0, x4);
  __m128i e1 = _mm_sub_epi16 (x0, x4);

  __m128i w2 = _mm_set1_epi16 (W2);
  __m128i w6 = _mm_set1_epi16 (W6);
  __m128i e2 = _mm_sub_epi16 (mul_fixed (x2, w6), mul_fixed (x6, w2));
  __m128i e3 = _mm_add_epi16 (mul_fixed (x2, w2), mul_fixed (x6, w6));

  __m128i t0 = _mm_add_epi16 (e0, e3);
  __m128i t3 = _mm_sub_epi16 (e0, e3);
  __m128i t1 = _mm_add_epi16 (e1, e2);
  __m128i t2 = _mm_sub_epi16 (e1, e2);

  // Odd part (x1, x3, x5, x7)
  __m128i w1 = _mm_set1_epi16 (W1);
  __m128i w3 = _mm_set1_epi16 (W3);
  __m128i w5 = _mm_set1_epi16 (W5);
  __m128i w7 = _mm_set1_epi16 (W7);

  __m128i o0 = _mm_add_epi16 (mul_fixed (x1, w7), mul_fixed (x7, w1));
  __m128i o1 = _mm_sub_epi16 (mul_fixed (x3, w3), mul_fixed (x5, w5));
  __m128i o2 = _mm_add_epi16 (mul_fixed (x3, w5), mul_fixed (x5, w3));
  __m128i o3 = _mm_sub_epi16 (mul_fixed (x1, w1), mul_fixed (x7, w7));

  __m128i b0 = _mm_add_epi16 (o0, o1);
  __m128i b1 = _mm_add_epi16 (o2, o3);
  __m128i b2 = _mm_sub_epi16 (o3, o2);
  __m128i b3 = _mm_sub_epi16 (o1, o0);

  // Final butterfly
  x0 = _mm_add_epi16 (t0, b1);
  x7 = _mm_sub_epi16 (t0, b1);
  x1 = _mm_add_epi16 (t1, b0);
  x6 = _mm_sub_epi16 (t1, b0);
  x2 = _mm_add_epi16 (t2, b3);
  x5 = _mm_sub_epi16 (t2, b3);
  x3 = _mm_add_epi16 (t3, b2);
  x4 = _mm_sub_epi16 (t3, b2);
}

// Performs an in-place 8x8 2D IDCT on 16-byte aligned int16_t[64] block
void
idct_8x8_sse2_impl (int16_t *block)
{
  __m128i r0 = _mm_load_si128 (reinterpret_cast< const __m128i * > (block + 0));
  __m128i r1 = _mm_load_si128 (reinterpret_cast< const __m128i * > (block + 8));
  __m128i r2 = _mm_load_si128 (reinterpret_cast< const __m128i * > (block + 16));
  __m128i r3 = _mm_load_si128 (reinterpret_cast< const __m128i * > (block + 24));
  __m128i r4 = _mm_load_si128 (reinterpret_cast< const __m128i * > (block + 32));
  __m128i r5 = _mm_load_si128 (reinterpret_cast< const __m128i * > (block + 40));
  __m128i r6 = _mm_load_si128 (reinterpret_cast< const __m128i * > (block + 48));
  __m128i r7 = _mm_load_si128 (reinterpret_cast< const __m128i * > (block + 56));

  // 1. Transpose so columns become rows, then run 1D IDCT (Row Pass)
  transpose_8x8 (r0, r1, r2, r3, r4, r5, r6, r7);
  idct_1d_8x (r0, r1, r2, r3, r4, r5, r6, r7);

  // 2. Transpose back, then run 1D IDCT (Column Pass)
  transpose_8x8 (r0, r1, r2, r3, r4, r5, r6, r7);
  idct_1d_8x (r0, r1, r2, r3, r4, r5, r6, r7);

  // 3. Final scaling shift (>> 3 for 2D 8x8 normalization) with rounding (+4)
  __m128i round = _mm_set1_epi16 (4);
  r0            = _mm_srai_epi16 (_mm_add_epi16 (r0, round), 3);
  r1            = _mm_srai_epi16 (_mm_add_epi16 (r1, round), 3);
  r2            = _mm_srai_epi16 (_mm_add_epi16 (r2, round), 3);
  r3            = _mm_srai_epi16 (_mm_add_epi16 (r3, round), 3);
  r4            = _mm_srai_epi16 (_mm_add_epi16 (r4, round), 3);
  r5            = _mm_srai_epi16 (_mm_add_epi16 (r5, round), 3);
  r6            = _mm_srai_epi16 (_mm_add_epi16 (r6, round), 3);
  r7            = _mm_srai_epi16 (_mm_add_epi16 (r7, round), 3);

  _mm_store_si128 (reinterpret_cast< __m128i * > (block + 0), r0);
  _mm_store_si128 (reinterpret_cast< __m128i * > (block + 8), r1);
  _mm_store_si128 (reinterpret_cast< __m128i * > (block + 16), r2);
  _mm_store_si128 (reinterpret_cast< __m128i * > (block + 24), r3);
  _mm_store_si128 (reinterpret_cast< __m128i * > (block + 32), r4);
  _mm_store_si128 (reinterpret_cast< __m128i * > (block + 40), r5);
  _mm_store_si128 (reinterpret_cast< __m128i * > (block + 48), r6);
  _mm_store_si128 (reinterpret_cast< __m128i * > (block + 56), r7);
}


auto
fdct_8x8_sse2 (std::int16_t *codec_block) -> void
{
  fdct_8x8_sse2_impl (codec_block);
}


auto
idct_8x8_sse2 (std::int16_t *codec_block) -> void
{
  idct_8x8_sse2_impl (codec_block);
}
}   // namespace dnodes::codecs::dct

#  endif
#endif
