/*
 * A306914  Square array A(n,k), n >= 0, k >= 1, read by antidiagonals, where
 *          column k is the expansion of g.f. 1/((1-x)^k+x^k).
 * https://oeis.org/A306914
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, look
 * Formula:   A(n,k) = Sum_{j=0..floor(n/k)} (-1)^j C(n+k-1, kj+k-1); antidiagonal t lists
 *            A(t-k+1, k) for k = t+1..1
 * Range:     i8 n <= 58, i16 n <= 178, i32 n <= 610, i64 n <= 2307,
 *            i128 n <= 8708, big any n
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
    int64_t k = (int64_t)(t + 1 - j), n = (int64_t)t - k + 1;
    seq_t s = 0;
    for (int64_t q = 0; k * q <= n; q++) {
        seq_t c = C(n + k - 1, k * q + k - 1);
        if (q & 1) s -= c; else s += c;
    }
    return s;
}
