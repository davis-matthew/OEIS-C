/*
 * A306684  Square array A(n,k), n >= 0, k >= 0, read by antidiagonals, where
 *          column k is the expansion of 2/(1 - x + sqrt(1 - 2*x +
 *          (1-4*k)*x^2)).
 * https://oeis.org/A306684
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = Sum_{j=0..floor(n/2)} k^j C(n,2j) Catalan(j); antidiagonal t lists A(j, t-j)
 * Range:     u8 n <= 50, u16 n <= 100, u32 n <= 245, u64 n <= 621,
 *            u128 n <= 1755, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-25)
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

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, t = 0;
    while ((t + 1) * (t + 2) / 2 <= N) t++;
    uint64_t j = N - t * (t + 1) / 2;              /* antidiagonal t, position j = 0..t */
    int64_t n = (int64_t)j, k = (int64_t)(t - j);
    seq_t s = 0, p = 1;
    for (int64_t i = 0; 2 * i <= n; i++) {
        s += p * C(n, 2 * i) * (C(2 * i, i) - C(2 * i, i + 1));
        p *= (seq_t)k;
    }
    return s;
}
