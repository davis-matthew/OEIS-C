/*
 * A038807  Future of the smallest-perizeroin komet in Kimberling's expulsion
 *          array (A035486).
 * https://oeis.org/A038807
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 2; a(n) = A007063(a(n-1)), where A007063(v) is found by
 *            tracing position v of row v back through Kimberling's expulsion
 *            array to row 1. Speedups: once the traced position leaves the
 *            folded zone, the remaining steps are just +1 each. Inside the
 *            folded zone, steps are taken 8 at a time using...
 * Range:     u8 n <= 22, u16 n <= 31, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: full, pass, 75 terms through n = 74 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define KB_B 8
#define KB_N ((int64_t)1 << KB_B)
#define KB_MASK ((uint64_t)KB_N - 1)

static int16_t kb_C[(1 << KB_B) * (1 << KB_B)];
static int16_t kb_R[(1 << KB_B) * (1 << KB_B)];
static int8_t kb_S[(1 << KB_B) * (1 << KB_B)];
static bool kb_ready = false;

static int64_t kb_ceil_half(int64_t x)
{
    return x >= 0 ? (x + 1) / 2 : -((-x) / 2);
}

/* For j = q*2^B + r and k = K*2^B + kap, while every step of the block stays
   folded, B steps give j' = S*q + K*C + R, where S, C and R depend only on
   (r, kap). */
static void kb_build(void)
{
    int64_t r, kap;
    for (r = 0; r < KB_N; r++) {
        for (kap = 0; kap < KB_N; kap++) {
            int64_t Q = KB_N, C = 0, rho = r;
            int t;
            for (t = 1; t <= KB_B; t++) {
                int64_t s = (rho % 2 != 0) ? 1 : -1;
                Q = s * (Q / 2);
                C = KB_N + s * (C / 2);
                rho = kap - (t - 1) + s * kb_ceil_half(rho);
            }
            {
                size_t idx = (size_t)(r * KB_N + kap);
                kb_S[idx] = (int8_t)Q;
                kb_C[idx] = (int16_t)C;
                kb_R[idx] = (int16_t)rho;
            }
        }
    }
    kb_ready = true;
}

/* A007063(v): trace position v of row v back to row 1 */
static uint64_t kb_trace(uint64_t v)
{
    uint64_t k, j;
    const uint64_t minK = (uint64_t)16 << KB_B;
    const uint64_t margin = (uint64_t)8 << KB_B;
    if (v <= 1) return v;
    k = v - 1;
    j = v;
    while (k >= 1) {
        if (j > 2 * (k - 1)) return j + k;  /* unfolded from now on: +1 per step */
        if (k >= minK && 2 * (k - 1) - j >= margin) {
            uint64_t q = j >> KB_B, r = j & KB_MASK;
            uint64_t K = k >> KB_B, kap = k & KB_MASK;
            size_t idx = (size_t)(r * (uint64_t)KB_N + kap);
            int64_t nj = (int64_t)kb_S[idx] * (int64_t)q
                       + (int64_t)K * (int64_t)kb_C[idx]
                       + (int64_t)kb_R[idx];
            j = (uint64_t)nj;
            k -= KB_B;
        } else {
            uint64_t c = (j + 1) >> 1;
            j = (j & 1) ? k + c : k - c;
            k--;
        }
    }
    return j;
}

#define KB_MEMO 512

seq_t a(idx_t n)
{
    static uint64_t orbit[KB_MEMO];
    static size_t len = 0;
    uint64_t v;
    idx_t i;
    if (!kb_ready) kb_build();
    if (len == 0) {
        orbit[0] = 2;
        len = 1;
    }
    while ((idx_t)len <= n && len < KB_MEMO) {
        orbit[len] = kb_trace(orbit[len - 1]);
        len++;
    }
    if (n < (idx_t)len) return (seq_t)orbit[n];
    v = orbit[len - 1];
    for (i = (idx_t)len - 1; i < n; i++) v = kb_trace(v);
    return (seq_t)v;
}
