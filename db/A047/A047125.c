/*
 * A047125  T(n,n-3), array T as in A047120.
 * https://oeis.org/A047125
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-3), where T(h,k) counts up/right lattice paths from
 *            (0,0) to (h,k) that touch the line y = x/4 only at lattice
 *            points; computed by the O(h*k) dynamic program of A047120 (a
 *            vertical step at column i from j-1 to j is forbidden when i mod
 *            4 != 0 and floor(i/4) = j-1)
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 19, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    idx_t h = n;
    idx_t k = n - 3;
    seq_t *dp = mem_new(seq_t, (size_t)(k + 1));
    if (!dp) return (seq_t)0;
    dp[0] = (seq_t)1;
    for (idx_t i = 0; i <= h; ++i) {
        for (idx_t j = 1; j <= k; ++j) {
            bool blocked = (i % 4 != 0) && (i / 4 == j - 1);
            if (!blocked) dp[j] = dp[j] + dp[j - 1];
        }
    }
    seq_t result = dp[k];
    mem_free(dp);
    return result;
}
