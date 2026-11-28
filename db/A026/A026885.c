/*
 * A026885  T(2n,n+3), T given by A026769.
 * https://oeis.org/A026885
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n, n+3), where T is A026769: T(n,0)=T(n,n)=1;
 *            T(2,1)=2; for n>=3 and 1<=k<=n-1, T(n,k) = T(n-1,k-1) +
 *            T(n-2,k-1) + T(n-1,k) if k<=(n-1)/2, else T(n,k) = T(n-1,k-1) +
 *            T(n-1,k)
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 16, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n;
    idx_t K = n + 3;
    seq_t *p2 = mem_new(seq_t, (size_t)K + 2);
    seq_t *p1 = mem_new(seq_t, (size_t)K + 2);
    seq_t *cur = mem_new(seq_t, (size_t)K + 2);
    seq_t result;

    /* row 0 in p2, row 1 in p1 */
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;

    for (idx_t r = 2; r <= R; ++r) {
        idx_t lim = r < K ? r : K;
        idx_t half = (r - 1) / 2;
        for (idx_t k = 0; k <= lim; ++k) {
            seq_t v;
            if (k == 0 || k == r) {
                v = 1;
            } else if (k <= half) {
                v = p1[k - 1] + p2[k - 1] + p1[k];
            } else {
                v = p1[k - 1] + p1[k];
            }
            cur[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    result = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
