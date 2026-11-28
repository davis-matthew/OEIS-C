/*
 * A337464  Square array T(n,k), n >= 0, k >= 0, read by antidiagonals, where
 *          column k is the expansion of sqrt(2 / ( (1+2*(k-4)*x+((k+4)*x)^2)
 *          * (1-(k+4)*x+sqrt(1+2*(k-4)*x+((k+4)*x)^2)) )).
 * https://oeis.org/A337464
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Sum_{j=0..n} (-k)^(n-j) C(2j,j) C(2n+1,2j) (0^0 = 1); antidiagonal s lists T(n, s-n)
 * Range:     i8 n <= 8, i16 n <= 34, i32 n <= 131, i64 n <= 369,
 *            i128 n <= 1066, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-26)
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
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    int64_t n = (int64_t)(N - s * (s + 1) / 2), k = (int64_t)s - n;   /* antidiagonal s lists T(n, s-n) */
    seq_t tot = 0;
    for (int64_t j = 0; j <= n; j++) {
        seq_t p = 1;
        for (int64_t e = 0; e < n - j; e++) p *= (seq_t)k;
        seq_t t = p * C(2 * j, j) * C(2 * n + 1, 2 * j);
        if ((n - j) & 1) tot -= t; else tot += t;
    }
    return tot;
}
