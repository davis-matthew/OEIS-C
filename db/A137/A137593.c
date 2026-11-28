/*
 * A137593  Triangle read by rows: matrix product A000012 * A136717.
 * https://oeis.org/A137593
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} A136717(j,k) (A000012 * A136717 as lower
 *            triangular matrices); A136717 rows from Jansson's recurrence:
 *            with t = floor(m/3), M(m,k) = (k+1-2t)*M(m-1,k) +
 *            (5t-k)*M(m-1,k-1) if m=3t, (k-2t)*M(m-1,k) + (5t+2-k)*M(m-1,k-1)
 *            if m=3t+1, (k-1-2t)*M(m-1,k) + (5t+4-k)*M(m-1,k-1) if m=3...
 * Range:     u8 n <= 19, u16 n <= 42, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n) ++r;
    idx_t k0 = n - (r * (r - 1)) / 2;

    seq_t *prev = mem_new(seq_t, r + 2);
    seq_t *cur = mem_new(seq_t, r + 2);
    seq_t *sum = mem_new(seq_t, r + 2);

    prev[1] = 1;
    sum[1] = 1;
    for (idx_t m = 2; m <= r; ++m) {
        idx_t t = m / 3;
        idx_t r3 = m % 3;
        idx_t L = m - m / 3;
        for (idx_t k = 0; k <= m; ++k) cur[k] = 0;
        for (idx_t k = L; k <= m; ++k) {
            seq_t c1, c2;
            if (r3 == 0) {
                c1 = (seq_t)k + 1 - (seq_t)(2 * t);
                c2 = (seq_t)(5 * t) - (seq_t)k;
            } else if (r3 == 1) {
                c1 = (seq_t)k - (seq_t)(2 * t);
                c2 = (seq_t)(5 * t + 2) - (seq_t)k;
            } else {
                c1 = (seq_t)k - 1 - (seq_t)(2 * t);
                c2 = (seq_t)(5 * t + 4) - (seq_t)k;
            }
            seq_t v = 0;
            if (k <= m - 1) v += c1 * prev[k];
            if (k >= 2) v += c2 * prev[k - 1];
            cur[k] = v;
        }
        for (idx_t k = 0; k <= m; ++k) {
            sum[k] += cur[k];
            prev[k] = cur[k];
        }
        prev[m + 1] = 0;
    }
    seq_t res = sum[k0];
    mem_free(prev);
    mem_free(cur);
    mem_free(sum);
    return res;
}
