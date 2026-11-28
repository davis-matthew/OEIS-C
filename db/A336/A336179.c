/*
 * A336179  Square array T(n,k), n >= 0, k >= 0, read by antidiagonals, where
 *          T(n,k) = Sum_{j=0..n} (-k)^j * binomial(n,j)^3.
 * https://oeis.org/A336179
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Sum_{j=0..n} (-k)^j C(n,j)^3 (0^0 = 1); antidiagonal s lists T(n, s-n)
 * Range:     i8 n <= 23, i16 n <= 50, i32 n <= 128, i64 n <= 317,
 *            i128 n <= 849, big any n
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
    seq_t tot = 0, p = 1;
    for (int64_t j = 0; j <= n; j++) {
        seq_t c = C(n, j), t = p * c * c * c;
        if (j & 1) tot -= t; else tot += t;
        p *= (seq_t)k;
    }
    return tot;
}
