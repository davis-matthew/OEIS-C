/*
 * A025189  a(n) = T(n,[ n/2 ]), where T is the array defined in A025177.
 * https://oeis.org/A025189
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,floor(n/2)) with T(n,k) = A027907(n,k) -
 *            A027907(n-1,k-1), where A027907(n,k) = [x^k] (1+x+x^2)^n,
 *            computed by the recurrence A027907(n,k) = A027907(n-1,k) +
 *            A027907(n-1,k-1) + A027907(n-1,k-2)
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 27, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t m = n / 2;
    seq_t *cur = mem_new(seq_t, (size_t)m + 1);
    seq_t prev = 0;
    cur[0] = 1;
    for (idx_t r = 1; r <= n; ++r) {
        if (r == n && m >= 1) prev = cur[m - 1];
        for (idx_t k = m; k >= 1; --k) {
            seq_t v = cur[k] + cur[k - 1];
            if (k >= 2) v += cur[k - 2];
            cur[k] = v;
        }
    }
    seq_t res = cur[m] - prev;
    mem_free(cur);
    return res;
}
