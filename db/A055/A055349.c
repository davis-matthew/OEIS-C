/*
 * A055349  Triangle of labeled mobiles (circular rooted trees) with n nodes
 *          and k leaves.
 * https://oeis.org/A055349
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, eigen
 * Formula:   T(n,k) = (n!/k!) |Stirling1(n-1, n-k)|, rows n >= 1, k = 1..n
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 57, u64 n <= 141,
 *            u128 n <= 386, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* products and sums only (exact mod 2^w in fixed widths) */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* 1..n */
    uint64_t M = n - 1, j = n - k;                  /* need c(M, j) */
    seq_t *c = mem_new(seq_t, M + 2);
    c[0] = 1;
    for (uint64_t m = 0; m < M; m++) {
        for (uint64_t t = m + 1; t >= 1; t--) c[t] = (seq_t)m * c[t] + c[t - 1];
        c[0] = (seq_t)m * c[0];
    }
    seq_t v = c[j];
    for (uint64_t t = k + 1; t <= n; t++) v *= (seq_t)t;
    mem_free(c);
    return v;
}
