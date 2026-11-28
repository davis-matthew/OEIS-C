/*
 * A374794  Number of deco polyominoes of height 2n and vertical height n.
 * https://oeis.org/A374794
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A121692(2n,n), where T(r,1) = T(r,r) = 1 and T(r,k) =
 *            k*T(r-1,k) + 2*T(r-1,k-1) + Sum_{j=1..k-2} T(r-1,j) for 2 <= k
 *            <= r-1. a(0) = 1 by convention
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 11, u128 n <= 18,
 *            big any n
 * Validated: full, pass, 233 terms through n = 232 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t cols = (size_t)n;
    seq_t *prev = mem_new(seq_t, cols + 2);
    seq_t *cur  = mem_new(seq_t, cols + 2);
    prev[1] = (seq_t)1;
    idx_t rows = 2 * n;
    for (idx_t r = 2; r <= rows; ++r) {
        idx_t kmax = (r < n) ? r : n;
        seq_t sum = 0;
        for (idx_t k = 1; k <= kmax; ++k) {
            if (k == 1 || k == r) {
                cur[k] = (seq_t)1;
            } else {
                cur[k] = (seq_t)k * prev[k] + (seq_t)2 * prev[k - 1] + sum;
            }
            if (k >= 2) sum += prev[k - 1];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[n];
    mem_free(prev);
    mem_free(cur);
    return res;
}
