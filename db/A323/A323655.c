/*
 * A323655  Number of non-isomorphic multiset partitions of weight n with at
 *          most 2 distinct vertices, or with at most 2 (not necessarily
 *          distinct) edges.
 * https://oeis.org/A323655
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(2*n) = (A005380(2*n) + A005986(n))/2; a(2*n+1) =
 *            A005380(2*n+1)/2, with A005380 = Euler transform of (k+1),
 *            A005986 = Euler transform of floor((k+3)/2)
 * Range:     u8 n <= 7, u16 n <= 17, u32 n <= 41, u64 n <= 108, u128 n <= 289,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static bool A323655_fixed(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0) return true;
    }
    return false;
}

static seq_t A323655_u128_to_seq(unsigned __int128 u)
{
    seq_t r = 0;
    int k;
    for (k = 3; k >= 0; k--) {
        r = r * 65536ULL;
        r = r * 65536ULL;
        r += (seq_t)(uint64_t)(uint32_t)(u >> (32 * k));
    }
    return r;
}

/* fixed width: division-free, exact modulo 2^128 */
static unsigned __int128 *A323655_fix_build(idx_t N, int mode)
{
    unsigned __int128 *dp = (unsigned __int128 *)calloc((size_t)N, sizeof(unsigned __int128));
    unsigned __int128 *c = (unsigned __int128 *)calloc((size_t)N, sizeof(unsigned __int128));
    idx_t j, t, p, k;
    dp[0] = 1;
    for (j = 1; j < N; j++) {
        idx_t m = (mode == 0) ? (j + 1) : ((j + 3) / 2);
        idx_t T = (N - 1) / j;
        for (t = 0; t <= T; t++) c[t] = 1;
        for (p = 1; p < m; p++)
            for (t = 1; t <= T; t++) c[t] += c[t - 1];
        for (k = N - 1; k >= j; k--) {
            unsigned __int128 s = dp[k];
            idx_t tmax = k / j;
            for (t = 1; t <= tmax; t++) s += c[t] * dp[k - j * t];
            dp[k] = s;
        }
    }
    free(c);
    return dp;
}

static unsigned __int128 *A323655_fA = NULL, *A323655_fB = NULL;
static idx_t A323655_flen = 0;

/* arbitrary precision: Euler transform recurrence with division */
static seq_t *A323655_big_build(idx_t N, int mode)
{
    uint64_t *b = (uint64_t *)calloc((size_t)N, sizeof(uint64_t));
    seq_t *r = mem_new(seq_t, (size_t)N);
    idx_t d, k, i;
    for (d = 1; d < N; d++) {
        uint64_t w;
        if (mode == 0) w = (uint64_t)d + (uint64_t)d * d;
        else w = (uint64_t)d * (uint64_t)((d + 3) / 2);
        for (k = d; k < N; k += d) b[k] += w;
    }
    r[0] = 1;
    for (i = 1; i < N; i++) {
        seq_t s = 0;
        for (k = 1; k <= i; k++) s += (seq_t)b[k] * r[i - k];
        r[i] = s / (seq_t)i;
    }
    free(b);
    return r;
}

static seq_t *A323655_bA = NULL, *A323655_bB = NULL;
static idx_t A323655_blen = 0;

seq_t a(idx_t n)
{
    if (A323655_fixed()) {
        if (A323655_flen <= n) {
            idx_t N = A323655_flen * 2;
            if (N < n + 1) N = n + 1;
            if (N < 16) N = 16;
            free(A323655_fA);
            free(A323655_fB);
            A323655_fA = A323655_fix_build(N, 0);
            A323655_fB = A323655_fix_build(N, 1);
            A323655_flen = N;
        }
        unsigned __int128 v = A323655_fA[n];
        if ((n & 1) == 0) v += A323655_fB[n / 2];
        return A323655_u128_to_seq(v >> 1);
    } else {
        if (A323655_blen <= n) {
            idx_t N = A323655_blen * 2;
            if (N < n + 1) N = n + 1;
            if (N < 16) N = 16;
            if (A323655_bA != NULL) mem_free(A323655_bA);
            if (A323655_bB != NULL) mem_free(A323655_bB);
            A323655_bA = A323655_big_build(N, 0);
            A323655_bB = A323655_big_build(N, 1);
            A323655_blen = N;
        }
        seq_t v = A323655_bA[n];
        if ((n & 1) == 0) v += A323655_bB[n / 2];
        return v / 2;
    }
}
