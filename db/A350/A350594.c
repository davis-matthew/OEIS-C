/*
 * A350594  Square array T(n,k), n >= 0, k >= 0, read by antidiagonals, where
 *          T(n,k) is Sum_{j=0..2*n} (-1)^(n+j) * binomial(2*n,j)^k.
 * https://oeis.org/A350594
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Sum_{j=0..2n} (-1)^(n+j) C(2n,j)^k; antidiagonal d lists T(i, d-i), i = 0..d
 * Range:     i8 n <= 22, i16 n <= 30, i32 n <= 58, i64 n <= 96, i128 n <= 177,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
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
    uint64_t N = (uint64_t)idx, d = 0;
    while ((d + 1) * (d + 2) / 2 <= N) d++;
    int64_t i = (int64_t)(N - d * (d + 1) / 2), k = (int64_t)d - i;
    seq_t r = 0;
    for (int64_t j = 0; j <= 2 * i; j++) {
        seq_t c = C(2 * i, j), p = 1;
        for (int64_t e = 0; e < k; e++) p *= c;
        if ((i + j) & 1) r -= p; else r += p;
    }
    return r;
}
