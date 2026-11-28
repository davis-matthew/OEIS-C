/*
 * A058401  Triangle of partial row sums of partition triangle A026820.
 * https://oeis.org/A058401
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n,m) = Sum_{k=m..n} A026820(n,k), where A026820(n,k) = number
 *            of partitions of n into parts <= k; triangle read by rows,
 *            global index n -> row r, column m
 * Range:     u8 n <= 45, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t r = 0, tot = 0;
    while (tot < n) { r++; tot += r; }
    idx_t m = n - (tot - r);   /* column, 1-based */

    seq_t *dp = mem_new(seq_t, (size_t)r + 1);
    dp[0] = 1;
    seq_t sum = 0;
    for (idx_t k = 1; k <= r; ++k) {
        for (idx_t i = k; i <= r; ++i) dp[i] += dp[i - k];
        if (k >= m) sum += dp[r];
    }
    mem_free(dp);
    return sum;
}
