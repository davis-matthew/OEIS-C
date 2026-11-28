/*
 * A127716  a(n) = A127714(n, n*(n+1)/2).
 * https://oeis.org/A127716
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A127714(n, n*(n+1)/2), where row 0 of A127714 is [1] and
 *            row r is built from row r-1 by inserting zeros at positions
 *            (j+1)*r - j*(j-1)/2, j=0..r, then taking partial sums
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *prev = mem_new(seq_t, 1);
    prev[0] = 1;
    for (size_t r = 1; r <= N; ++r) {
        size_t Lnew = (r + 1) * (r + 2) / 2;
        seq_t *cur = mem_new(seq_t, Lnew);
        size_t j = 0;
        size_t pp = 0;
        size_t zpos = r; /* j = 0: (0+1)*r - 0 */
        bool more = true;
        for (size_t i = 0; i < Lnew; ++i) {
            if (more && i == zpos) {
                cur[i] = 0;
                ++j;
                if (j <= r)
                    zpos = (j + 1) * r - j * (j - 1) / 2;
                else
                    more = false;
            } else {
                cur[i] = prev[pp++];
            }
        }
        for (size_t i = 1; i < Lnew; ++i)
            cur[i] += cur[i - 1];
        mem_free(prev);
        prev = cur;
    }
    seq_t res = prev[N * (N + 1) / 2];
    mem_free(prev);
    return res;
}
