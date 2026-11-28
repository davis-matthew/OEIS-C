/*
 * A340748  Numbers m > 3 such that m-1, m, m+1 belong to A307002.
 * https://oeis.org/A340748
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m>3 such that m-1, m, m+1 are all >1 and not of the
 *            form (3*i*j - A319929(i,j))/2 with i,j>1 (A307002); found by
 *            sieve with doubling bound
 * Range:     u8 n <= 4, u16 n <= 115, u32 n <= 852, u64 n <= 852,
 *            u128 n <= 852, big any n
 * Validated: full, pass, 852 terms through n = 852 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t limit = 1 << 14;
    for (;;) {
        uint8_t *rep = (uint8_t *)calloc((size_t)limit + 2, 1);
        if (!rep) return (seq_t)0;
        for (idx_t i = 2; ; ++i) {
            bool any = false;
            for (idx_t j = 2; ; ++j) {
                idx_t sub;
                if ((i & 1) == 0)
                    sub = (j & 1) ? i : 0;
                else
                    sub = (j & 1) ? (i + j - 1) : j;
                idx_t v = (3 * i * j - sub) / 2;
                if (v > limit) break;
                rep[v] = 1;
                if (j == 2) any = true;
            }
            if (!any) break;
        }
        idx_t count = 0;
        idx_t ans = 0;
        for (idx_t m = 4; m + 1 <= limit; ++m) {
            if (!rep[m - 1] && !rep[m] && !rep[m + 1]) {
                ++count;
                if (count == n) { ans = m; break; }
            }
        }
        free(rep);
        if (count >= n) return (seq_t)ans;
        limit <<= 1;
    }
}
