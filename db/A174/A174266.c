/*
 * A174266  Irregular triangle read by rows: T(n,k) = Sum_{i=0..k} (-1)^i *
 *          binomial(3*n+1,i) * binomial(k+3-i,3)^n, 0 <= k <= 3*(n-1).
 * https://oeis.org/A174266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = Sum_{i=0..k} (-1)^i C(3n+1,i) C(k+3-i,3)^n (Voloshyn); row n >= 1 has
 *            k = 0..3n-3
 * Range:     u8 n <= 7, u16 n <= 16, u32 n <= 40, u64 n <= 101, u128 n <= 263,
 *            big any n
 * Validated: full, pass, 1335 terms through n = 1335 (2026-11-25)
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

/* sums and products only: exact mod 2^w in fixed widths */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1, cum = 0;
    while (cum + 3 * n - 2 < N) { cum += 3 * n - 2; n++; }
    uint64_t k = N - cum - 1;
    seq_t s = 0;
    for (uint64_t i = 0; i <= k; i++) {
        uint64_t m = k + 3 - i;
        seq_t c3 = (seq_t)(m * (m - 1) * (m - 2) / 6), p = 1;
        for (uint64_t e = 0; e < n; e++) p *= c3;
        seq_t t = C(3 * n + 1, i) * p;
        if (i & 1) s -= t; else s += t;
    }
    return s;
}
