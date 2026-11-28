/*
 * A360026  a(n) = Sum_{k=0..floor(n/4)} (-1)^k * binomial(n-3*k,k) *
 *          Catalan(k).
 * https://oeis.org/A360026
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..floor(n/4)} (-1)^k C(n-3k,k) Catalan(k) (sums and products only)
 * Range:     i8 n <= 19, i16 n <= 30, i32 n <= 56, i64 n <= 105,
 *            i128 n <= 202, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(int64_t ni, int64_t ki)
{
    if (ni < 0 || ki < 0 || ki > ni) return 0;
    uint64_t n = (uint64_t)ni, k = (uint64_t)ki;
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

seq_t a(idx_t n)
{
    int64_t N = (int64_t)n;
    seq_t s = 0;
    for (int64_t k = 0; 4 * k <= N; k++) {
        seq_t t = C(N - 3 * k, k) * (C(2 * k, k) - C(2 * k, k + 1));
        if (k & 1) s -= t; else s += t;
    }
    return s;
}
