/*
 * A256061  Number T(n,k) of 2n-length strings of balanced parentheses of
 *          exactly k different types; triangle T(n,k), n>=0, 0<=k<=n, read by
 *          rows.
 * https://oeis.org/A256061
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Catalan(n) Sum_{i=0..k} (-1)^i C(k,i) (k-i)^n (T(0,0) = 1)
 * Range:     u8 n <= 12, u16 n <= 23, u32 n <= 50, u64 n <= 126,
 *            u128 n <= 315, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(uint64_t n, uint64_t k)
{
    if (k > n) return 0;
    if (n > R || !PC) {
        uint64_t NR = R ? R : 64;
        while (NR < n) NR *= 2;
        mem_free(PC);
        PC = mem_new(seq_t, (NR + 1) * (NR + 1));
        for (uint64_t i = 0; i <= NR; i++) {
            PC[i * (NR + 1)] = 1;
            for (uint64_t j = 1; j <= i; j++) PC[i * (NR + 1) + j] = PC[(i - 1) * (NR + 1) + j - 1] + (j < i ? PC[(i - 1) * (NR + 1) + j] : (seq_t)0);
        }
        R = NR;
    }
    return PC[n * (R + 1) + k];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    seq_t cat = C(2 * n, n) - C(2 * n, n + 1), s = 0;
    for (uint64_t i = 0; i <= k; i++) {
        seq_t p = 1;
        for (uint64_t e = 0; e < n; e++) p *= (seq_t)(k - i);
        seq_t t = C(k, i) * p;
        if (i & 1) s -= t; else s += t;
    }
    return s * cat;
}
