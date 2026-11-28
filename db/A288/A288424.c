/*
 * A288424  Partial sums of A288384.
 * https://oeis.org/A288424
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A288384(k), where A288384(k) = A274650(k,0)
 *            - k (built by greedy row-by-row search with bitsets)
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint64_t u64_a288424;

static size_t B_C = 0, B_W = 0, B_built = 0;
static u64_a288424 *B_col = 0, *B_diag = 0, *B_anti = 0, *B_row = 0;
static long long *B_c0 = 0;

static void A288384_reset(size_t C, size_t W)
{
    free(B_col); free(B_diag); free(B_anti); free(B_row); free(B_c0);
    B_C = C; B_W = W; B_built = 0;
    B_col  = (u64_a288424 *)calloc(C * W, sizeof(u64_a288424));
    B_diag = (u64_a288424 *)calloc(C * W, sizeof(u64_a288424));
    B_anti = (u64_a288424 *)calloc(2 * C * W, sizeof(u64_a288424));
    B_row  = (u64_a288424 *)calloc(W, sizeof(u64_a288424));
    B_c0   = (long long *)calloc(C, sizeof(long long));
}

static int A288384_build_row(size_t r)
{
    size_t W = B_W, k, w;
    memset(B_row, 0, W * sizeof(u64_a288424));
    for (k = 0; k <= r; ++k) {
        u64_a288424 *c = B_col + k * W, *d = B_diag + (r - k) * W, *an = B_anti + (r + k) * W;
        long long v = -1;
        for (w = 0; w < W; ++w) {
            u64_a288424 m = ~(B_row[w] | c[w] | d[w] | an[w]);
            if (m) { v = (long long)(w * 64 + (size_t)__builtin_ctzll(m)); break; }
        }
        if (v < 0) return 0;
        {
            size_t ww = (size_t)v >> 6;
            u64_a288424 b = (u64_a288424)1 << ((size_t)v & 63);
            B_row[ww] |= b; c[ww] |= b; d[ww] |= b; an[ww] |= b;
        }
        if (k == 0) B_c0[r] = v;
    }
    B_built = r + 1;
    return 1;
}

static void A288384_ensure(size_t N)
{
    if (B_C == 0 || N >= B_C) {
        size_t C = N + 1 + N / 4 + 64;
        size_t W = B_W ? B_W : 4;
        while (W * 32 < C) W *= 2;
        A288384_reset(C, W);
    }
    while (B_built <= N) {
        if (!A288384_build_row(B_built)) {
            A288384_reset(B_C, B_W * 2);
        }
    }
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n, k;
    seq_t s = 0;
    A288384_ensure(N);
    for (k = 0; k <= N; ++k) {
        s += (seq_t)B_c0[k] - (seq_t)k;
    }
    return s;
}
