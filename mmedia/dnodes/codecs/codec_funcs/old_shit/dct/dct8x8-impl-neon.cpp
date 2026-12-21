#if 0
#  include <arm_neon.h>
#  include <cstdint>

// Fixed-point constants scaled by 2^13 (8192)
// C_k = cos(k * pi / 16) * sqrt(2)
#  define W1 11363   // sqrt(2) * cos(1*pi/16)
#  define W2 10703   // sqrt(2) * cos(2*pi/16)
#  define W3 9633    // sqrt(2) * cos(3*pi/16)
#  define W4 8192    // sqrt(2) * cos(4*pi/16) == 1.0 * 8192
#  define W5 6436    // sqrt(2) * cos(5*pi/16)
#  define W6 4433    // sqrt(2) * cos(6*pi/16)
#  define W7 2260    // sqrt(2) * cos(7*pi/16)

// Helper macro to transpose an 8x8 matrix of 16-bit integers in registers
static inline void transpose_8x8_s16(int16x8_t &r0, int16x8_t &r1, int16x8_t &r2, int16x8_t &r3,
                                     int16x8_t &r4, int16x8_t &r5, int16x8_t &r6, int16x8_t &r7) {
    int16x8x2_t t01 = vtrnq_s16(r0, r1);
    int16x8x2_t t23 = vtrnq_s16(r2, r3);
    int16x8x2_t t45 = vtrnq_s16(r4, r5);
    int16x8x2_t t67 = vtrnq_s16(r6, r7);

    int32x4x2_t u02 = vtrnq_s32(vreinterpretq_s32_s16(t01.val[0]), vreinterpretq_s32_s16(t23.val[0]));
    int32x4x2_t u13 = vtrnq_s32(vreinterpretq_s32_s16(t01.val[1]), vreinterpretq_s32_s16(t23.val[1]));
    int32x4x2_t u46 = vtrnq_s32(vreinterpretq_s32_s16(t45.val[0]), vreinterpretq_s32_s16(t67.val[0]));
    int32x4x2_t u57 = vtrnq_s32(vreinterpretq_s32_s16(t45.val[1]), vreinterpretq_s32_s16(t67.val[1]));

    r0 = vreinterpretq_s16_s64(vcombine_s64(vget_low_s64(vreinterpretq_s64_s32(u02.val[0])),
                                            vget_low_s64(vreinterpretq_s64_s32(u46.val[0]))));
    r1 = vreinterpretq_s16_s64(vcombine_s64(vget_low_s64(vreinterpretq_s64_s32(u13.val[0])),
                                            vget_low_s64(vreinterpretq_s64_s32(u57.val[0]))));
    r2 = vreinterpretq_s16_s64(vcombine_s64(vget_low_s64(vreinterpretq_s64_s32(u02.val[1])),
                                            vget_low_s64(vreinterpretq_s64_s32(u46.val[1]))));
    r3 = vreinterpretq_s16_s64(vcombine_s64(vget_low_s64(vreinterpretq_s64_s32(u13.val[1])),
                                            vget_low_s64(vreinterpretq_s64_s32(u57.val[1]))));
    r4 = vreinterpretq_s16_s64(vcombine_s64(vget_high_s64(vreinterpretq_s64_s32(u02.val[0])),
                                            vget_high_s64(vreinterpretq_s64_s32(u46.val[0]))));
    r5 = vreinterpretq_s16_s64(vcombine_s64(vget_high_s64(vreinterpretq_s64_s32(u13.val[0])),
                                            vget_high_s64(vreinterpretq_s64_s32(u57.val[0]))));
    r6 = vreinterpretq_s16_s64(vcombine_s64(vget_high_s64(vreinterpretq_s64_s32(u02.val[1])),
                                            vget_high_s64(vreinterpretq_s64_s32(u46.val[1]))));
    r7 = vreinterpretq_s16_s64(vcombine_s64(vget_high_s64(vreinterpretq_s64_s32(u13.val[1])),
                                            vget_high_s64(vreinterpretq_s64_s32(u57.val[1]))));
}

// Performs 1D IDCT across 8 columns simultaneously (each vector holds 1 element from 8 rows)
static inline void idct_1d_8vec(int16x8_t &x0, int16x8_t &x1, int16x8_t &x2, int16x8_t &x3,
                                int16x8_t &x4, int16x8_t &x5, int16x8_t &x6, int16x8_t &x7,
                                int shift) {
    // 1. Even part (x0, x2, x4, x6)
    int32x4_t s0_lo = vshll_n_s16(vget_low_s16(x0), 13);
    int32x4_t s0_hi = vshll_n_s16(vget_high_s16(x0), 13);
    int32x4_t s4_lo = vshll_n_s16(vget_low_s16(x4), 13);
    int32x4_t s4_hi = vshll_n_s16(vget_high_s16(x4), 13);

    int32x4_t t0_lo = vaddq_s32(s0_lo, s4_lo);
    int32x4_t t0_hi = vaddq_s32(s0_hi, s4_hi);
    int32x4_t t1_lo = vsubq_s32(s0_lo, s4_lo);
    int32x4_t t1_hi = vsubq_s32(s0_hi, s4_hi);

    // Rotations for x2, x6
    int32x4_t t2_lo = vsubq_s32(vmull_n_s16(vget_low_s16(x2), W6), vmull_n_s16(vget_low_s16(x6), W2));
    int32x4_t t2_hi = vsubq_s32(vmull_n_s16(vget_high_s16(x2), W6), vmull_n_s16(vget_high_s16(x6), W2));
    int32x4_t t3_lo = vaddq_s32(vmull_n_s16(vget_low_s16(x2), W2), vmull_n_s16(vget_low_s16(x6), W6));
    int32x4_t t3_hi = vaddq_s32(vmull_n_s16(vget_high_s16(x2), W2), vmull_n_s16(vget_high_s16(x6), W6));

    int32x4_t e0_lo = vaddq_s32(t0_lo, t3_lo);
    int32x4_t e0_hi = vaddq_s32(t0_hi, t3_hi);
    int32x4_t e3_lo = vsubq_s32(t0_lo, t3_lo);
    int32x4_t e3_hi = vsubq_s32(t0_hi, t3_hi);
    int32x4_t e1_lo = vaddq_s32(t1_lo, t2_lo);
    int32x4_t e1_hi = vaddq_s32(t1_hi, t2_hi);
    int32x4_t e2_lo = vsubq_s32(t1_lo, t2_lo);
    int32x4_t e2_hi = vsubq_s32(t1_hi, t2_hi);

    // 2. Odd part (x1, x3, x5, x7)
    int32x4_t o0_lo = vsubq_s32(vmull_n_s16(vget_low_s16(x1), W7), vmull_n_s16(vget_low_s16(x7), W1));
    int32x4_t o0_hi = vsubq_s32(vmull_n_s16(vget_high_s16(x1), W7), vmull_n_s16(vget_high_s16(x7), W1));
    int32x4_t o1_lo = vaddq_s32(vmull_n_s16(vget_low_s16(x1), W1), vmull_n_s16(vget_low_s16(x7), W7));
    int32x4_t o1_hi = vaddq_s32(vmull_n_s16(vget_high_s16(x1), W1), vmull_n_s16(vget_high_s16(x7), W7));

    int32x4_t o2_lo = vsubq_s32(vmull_n_s16(vget_low_s16(x5), W3), vmull_n_s16(vget_low_s16(x3), W5));
    int32x4_t o2_hi = vsubq_s32(vmull_n_s16(vget_high_s16(x5), W3), vmull_n_s16(vget_high_s16(x3), W5));
    int32x4_t o3_lo = vaddq_s32(vmull_n_s16(vget_low_s16(x5), W5), vmull_n_s16(vget_low_s16(x3), W3));
    int32x4_t o3_hi = vaddq_s32(vmull_n_s16(vget_high_s16(x5), W5), vmull_n_s16(vget_high_s16(x3), W3));

    int32x4_t b0_lo = vaddq_s32(o1_lo, o3_lo);
    int32x4_t b0_hi = vaddq_s32(o1_hi, o3_hi);
    int32x4_t b3_lo = vsubq_s32(o1_lo, o3_lo);
    int32x4_t b3_hi = vsubq_s32(o1_hi, o3_hi);

    int32x4_t b1_lo = vaddq_s32(o0_lo, o2_lo);
    int32x4_t b1_hi = vaddq_s32(o0_hi, o2_hi);
    int32x4_t b2_lo = vsubq_s32(o0_lo, o2_lo);
    int32x4_t b2_hi = vsubq_s32(o0_hi, o2_hi);

    // Final rotation on b2, b3 by 1/sqrt(2) (~ 181 / 256)
    int32x4_t r2_lo = vshrq_n_s32(vmulq_n_s32(vsubq_s32(b3_lo, b2_lo), 181), 8);
    int32x4_t r2_hi = vshrq_n_s32(vmulq_n_s32(vsubq_s32(b3_hi, b2_hi), 181), 8);
    int32x4_t r3_lo = vshrq_n_s32(vmulq_n_s32(vaddq_s32(b3_lo, b2_lo), 181), 8);
    int32x4_t r3_hi = vshrq_n_s32(vmulq_n_s32(vaddq_s32(b3_hi, b2_hi), 181), 8);

    // 3. Combine Even + Odd, round, shift, and narrow back to int16x8_t
    int32x4_t vshift = vdupq_n_s32(-shift);

#  define FINALIZE_ROW(out, e_l, e_h, o_l, o_h)               \
    out = vcombine_s16 (                                      \
      vqmovn_s32 (vrshlq_s32 (vaddq_s32 (e_l, o_l), vshift)), \
      vqmovn_s32 (vrshlq_s32 (vaddq_s32 (e_h, o_h), vshift)))

#  define FINALIZE_ROW_SUB(out, e_l, e_h, o_l, o_h)           \
    out = vcombine_s16 (                                      \
      vqmovn_s32 (vrshlq_s32 (vsubq_s32 (e_l, o_l), vshift)), \
      vqmovn_s32 (vrshlq_s32 (vsubq_s32 (e_h, o_h), vshift)))

    FINALIZE_ROW(x0, e0_lo, e0_hi, b0_lo, b0_hi);
    FINALIZE_ROW(x1, e1_lo, e1_hi, r3_lo, r3_hi);
    FINALIZE_ROW(x2, e2_lo, e2_hi, r2_lo, r2_hi);
    FINALIZE_ROW(x3, e3_lo, e3_hi, b1_lo, b1_hi);
    FINALIZE_ROW_SUB(x4, e3_lo, e3_hi, b1_lo, b1_hi);
    FINALIZE_ROW_SUB(x5, e2_lo, e2_hi, r2_lo, r2_hi);
    FINALIZE_ROW_SUB(x6, e1_lo, e1_hi, r3_lo, r3_hi);
    FINALIZE_ROW_SUB(x7, e0_lo, e0_hi, b0_lo, b0_hi);

#  undef FINALIZE_ROW
#  undef FINALIZE_ROW_SUB
}

// Main 8x8 2D IDCT function
// block: pointer to 64 int16_t DCT coefficients (in-place transform)
void idct_8x8_neon(int16_t *block) {
    // Load 8 rows of 8x int16_t
    int16x8_t r0 = vld1q_s16(block + 0 * 8);
    int16x8_t r1 = vld1q_s16(block + 1 * 8);
    int16x8_t r2 = vld1q_s16(block + 2 * 8);
    int16x8_t r3 = vld1q_s16(block + 3 * 8);
    int16x8_t r4 = vld1q_s16(block + 4 * 8);
    int16x8_t r5 = vld1q_s16(block + 5 * 8);
    int16x8_t r6 = vld1q_s16(block + 6 * 8);
    int16x8_t r7 = vld1q_s16(block + 7 * 8);

    // Pass 1: Column-wise 1D IDCT (shift by 11 keeps 2 extra bits of precision)
    idct_1d_8vec(r0, r1, r2, r3, r4, r5, r6, r7, 11);

    // Transpose 8x8 block in NEON registers
    transpose_8x8_s16(r0, r1, r2, r3, r4, r5, r6, r7);

    // Pass 2: Row-wise 1D IDCT (shift by 18 completes scaling: 11 + 18 - 26 = 3 -> /8)
    idct_1d_8vec(r0, r1, r2, r3, r4, r5, r6, r7, 18);

    // Transpose back to original orientation
    transpose_8x8_s16(r0, r1, r2, r3, r4, r5, r6, r7);

    // Store result back to memory
    vst1q_s16(block + 0 * 8, r0);
    vst1q_s16(block + 1 * 8, r1);
    vst1q_s16(block + 2 * 8, r2);
    vst1q_s16(block + 3 * 8, r3);
    vst1q_s16(block + 4 * 8, r4);
    vst1q_s16(block + 5 * 8, r5);
    vst1q_s16(block + 6 * 8, r6);
    vst1q_s16(block + 7 * 8, r7);
}
#endif
