/*
 * A180246  Triangle T(n,k) read by rows: T(n,k) = Sum_{j=0..k} (-1)^j
 *          *binomial(n+1,j)*(k+2-j)^n, 0 <= k < n.
 * https://oeis.org/A180246
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl, easy
 * Formula:   T(n,k) = Sum_{j=0..k} (-1)^j C(n+1,j) (k+2-j)^n, rows n >= 1, k = 0..n-1
 * Range:     i8 n <= 16, i16 n <= 38, i32 n <= 83, i64 n <= 218,
 *            i128 n <= 608, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-25)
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
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    k -= 1;
    seq_t s = 0;
    for (uint64_t j = 0; j <= k; j++) {
        seq_t p = 1;
        for (uint64_t e = 0; e < n; e++) p *= (seq_t)(k + 2 - j);
        seq_t t = C(n + 1, j) * p;
        if (j & 1) s -= t; else s += t;
    }
    return s;
}
