/*
 * A328747  Square array T(n,k), n >= 0, k >= 0, read by antidiagonals, where
 *          T(n,k) is Sum_{i=0..n} (-1)^(n-i)*binomial(n,i)*Sum_{j=0..i}
 *          binomial(i,j)^k.
 * https://oeis.org/A328747
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=0..n} (-1)^(n-i) C(n,i) Sum_{j=0..i} C(i,j)^k; antidiagonal s lists T(i, s-i)
 * Range:     u8 n <= 38, u16 n <= 59, u32 n <= 110, u64 n <= 180,
 *            u128 n <= 336, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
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

/* T(n,k) = Sum_{i=0..n} (-1)^(n-i) C(n,i) Sum_{j=0..i} C(i,j)^k: sums and products only */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    int64_t n = (int64_t)(N - s * (s + 1) / 2), k = (int64_t)s - n;
    seq_t tot = 0;
    for (int64_t i = 0; i <= n; i++) {
        seq_t in = 0;
        for (int64_t j = 0; j <= i; j++) { seq_t c = C(i, j), p = 1; for (int64_t e = 0; e < k; e++) p *= c; in += p; }
        seq_t w = C(n, i);
        for (int64_t e = 0; e < n - i; e++) w *= (seq_t)1;
        if ((n - i) & 1) tot -= w * in; else tot += w * in;
    }
    return tot;
}
