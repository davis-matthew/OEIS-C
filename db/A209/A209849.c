/*
 * A209849  Triangle read by rows: coefficients of polynomials in Sum_{k =
 *          0..t} k^n * binomial(t,k).
 * https://oeis.org/A209849
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, easy, tabl
 * Formula:   T(n,k) = Sum_{j=0..n} (-1)^(n+k) (-2)^(n-j) S2(n,j) |S1(j,k)|; rows n >= 1, k = 1..n
 * Range:     i8 n <= 23, i16 n <= 56, i32 n <= 121, i64 n <= 301,
 *            i128 n <= 744, big any n
 * Validated: full, pass, 9870 terms through n = 9870 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Stirling numbers by their additive recurrences: exact mod 2^w */
static seq_t *S2 = NULL, *S1 = NULL;
static uint64_t R = 0;

static void need(uint64_t m)
{
    if (m <= R && S2) return;
    uint64_t NR = R ? R : 64;
    while (NR < m) NR *= 2;
    mem_free(S2); mem_free(S1);
    S2 = mem_new(seq_t, (NR + 1) * (NR + 1)); S1 = mem_new(seq_t, (NR + 1) * (NR + 1));
    S2[0] = 1; S1[0] = 1;
    for (uint64_t i = 1; i <= NR; i++)
        for (uint64_t j = 1; j <= i; j++) {
            S2[i * (NR + 1) + j] = (seq_t)j * S2[(i - 1) * (NR + 1) + j] + S2[(i - 1) * (NR + 1) + j - 1];
            S1[i * (NR + 1) + j] = (seq_t)(i - 1) * S1[(i - 1) * (NR + 1) + j] + S1[(i - 1) * (NR + 1) + j - 1];
        }
    R = NR;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    need(n);
    seq_t s = 0;
    for (uint64_t j = k; j <= n; j++) {
        seq_t p = 1;
        for (uint64_t i = 0; i < n - j; i++) p *= (seq_t)2;
        seq_t t = p * S2[n * (R + 1) + j] * S1[j * (R + 1) + k];
        if ((n + k + (n - j)) & 1) s -= t; else s += t;
    }
    return s;
}
