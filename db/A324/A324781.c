/*
 * A324781  South-East spoke of spiral in A274641.
 * https://oeis.org/A324781
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   simulation. Fill the square spiral
 *            (0,0),(1,0),(1,1),(0,1),(-1,1),... giving each cell the smallest
 *            nonnegative integer that does not already appear in its row,
 *            column, diagonal or antidiagonal (A274641). a(n) = value at cell
 *            (n,-n)
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   ctz_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/ctz_u64.h"

static uint32_t *g_spoke = NULL;
static long long g_N = -1;

static void build_spiral(long long N)
{
    long long R = 2 * N + 1;          /* rows / cols */
    long long D = 4 * N + 1;          /* diagonals / antidiagonals */
    long long W = (8 * N + 8) / 64 + 1; /* words per line bitset */
    uint64_t *rows = (uint64_t *)calloc((size_t)(R * W), sizeof(uint64_t));
    uint64_t *cols = (uint64_t *)calloc((size_t)(R * W), sizeof(uint64_t));
    uint64_t *dia  = (uint64_t *)calloc((size_t)(D * W), sizeof(uint64_t));
    uint64_t *ant  = (uint64_t *)calloc((size_t)(D * W), sizeof(uint64_t));
    uint32_t *sp = (uint32_t *)malloc((size_t)(N + 1) * sizeof(uint32_t));
    long long x = 0, y = 0, k;
    uint32_t last = 0;

#define PLACE() do { \
        uint64_t *pr = rows + (y + N) * W; \
        uint64_t *pc = cols + (x + N) * W; \
        uint64_t *pd = dia + (x - y + 2 * N) * W; \
        uint64_t *pa = ant + (x + y + 2 * N) * W; \
        long long w_; uint32_t v_ = 0; \
        for (w_ = 0; w_ < W; w_++) { \
            uint64_t m_ = pr[w_] | pc[w_] | pd[w_] | pa[w_]; \
            if (m_ != ~(uint64_t)0) { \
                v_ = (uint32_t)(w_ * 64 + ctz_u64(~m_)); break; \
            } \
        } \
        { uint64_t b_ = (uint64_t)1 << (v_ & 63); long long q_ = v_ >> 6; \
          pr[q_] |= b_; pc[q_] |= b_; pd[q_] |= b_; pa[q_] |= b_; } \
        last = v_; \
    } while (0)

    PLACE();
    sp[0] = last;
    for (k = 1; k <= N; k++) {
        x++;
        PLACE();
        while (y < k) { y++; PLACE(); }
        while (x > -k) { x--; PLACE(); }
        while (y > -k) { y--; PLACE(); }
        while (x < k) { x++; PLACE(); }
        sp[k] = last; /* cell (k,-k) */
    }
#undef PLACE

    free(rows); free(cols); free(dia); free(ant);
    if (g_spoke) free(g_spoke);
    g_spoke = sp;
    g_N = N;
}

seq_t a(idx_t n)
{
    if ((long long)n > g_N) {
        long long N = (long long)n;
        if (N < 2 * g_N) N = 2 * g_N;
        if (N < 64) N = 64;
        build_spiral(N);
    }
    return (seq_t)g_spoke[n];
}
