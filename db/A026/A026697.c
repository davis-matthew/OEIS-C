/*
 * A026697  T(2n-1,n-2), T given by A026692.
 * https://oeis.org/A026697
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n-2), where T is A026692 (rows start at 0):
 *            T(r,0)=T(r,r)=1; for 1<=k<=r-1, T(r,k)=T(r-1,k-1)+T(r-1,k)
 *            (+T(r-2,k-1) if k or r-k is 2h with 1<=h<=floor(r/4))
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)(2 * n - 1);
    size_t K = (size_t)(n - 2);
    seq_t *p2 = mem_new(seq_t, K + 2);
    seq_t *p1 = mem_new(seq_t, K + 2);
    seq_t *cur = mem_new(seq_t, K + 2);
    seq_t res;
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;
    for (size_t r = 2; r <= N; ++r) {
        size_t lim = (r < K) ? r : K;
        size_t q = r / 4;
        cur[0] = 1;
        for (size_t k = 1; k <= lim; ++k) {
            if (k == r) {
                cur[k] = 1;
                continue;
            }
            seq_t v = p1[k - 1] + p1[k];
            bool inc = false;
            size_t h = k / 2;
            if ((k & 1U) == 0U && h >= 1U && h <= q)
                inc = true;
            size_t m = r - k;
            h = m / 2;
            if ((m & 1U) == 0U && h >= 1U && h <= q)
                inc = true;
            if (inc)
                v = v + p2[k - 1];
            cur[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    res = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
