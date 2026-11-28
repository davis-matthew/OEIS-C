/*
 * A347429  a(n) is the alternating sum of the n-th row of A047920.
 * https://oeis.org/A347429
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (-1)^k * T(n,k), T(n,0) = n!, T(n,k) =
 *            T(n,k-1) - T(n-1,k-1) (A047920 rows)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 21, u128 n <= 34,
 *            big any n
 * Validated: full, pass, 451 terms through n = 450 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t r = (size_t)n;
    seq_t *cur = mem_new(seq_t, r + 1);
    seq_t pos = 0, neg = 0;
    cur[0] = 1;
    for (size_t i = 1; i <= r; ++i)
        cur[i] = cur[i - 1] * (seq_t)i;
    for (size_t k = 0; k <= r; ++k) {
        if (k & 1) neg += cur[r];
        else       pos += cur[r];
        for (size_t i = r; i > k; --i)
            cur[i] = cur[i] - cur[i - 1];
    }
    mem_free(cur);
    return pos - neg;
}
