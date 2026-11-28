/*
 * A026699  T(n,0) + T(n,1) + ... + T(n,n), T given by A026692.
 * https://oeis.org/A026699
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), T = A026692: T(n,0)=T(n,n)=1;
 *            T(n,k)=T(n-1,k-1)+T(n-1,k)+[k or n-k in
 *            {2,4,..,2*floor(n/4)}]*T(n-2,k-1)
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 28, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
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
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2U);
    seq_t *p1 = mem_new(seq_t, N + 2U);
    seq_t *cur = mem_new(seq_t, N + 2U);
    seq_t total = (seq_t)0;

    for (size_t r = 0U; r <= N; ++r) {
        cur[0] = (seq_t)1;
        cur[r] = (seq_t)1;
        if (r >= 2U) {
            size_t lim2 = 2U * (r / 4U);
            for (size_t k = 1U; k < r; ++k) {
                seq_t v = p1[k - 1U] + p1[k];
                size_t m = r - k;
                bool inc = ((k & 1U) == 0U && k >= 2U && k <= lim2) ||
                           ((m & 1U) == 0U && m >= 2U && m <= lim2);
                if (inc)
                    v = v + p2[k - 1U];
                cur[k] = v;
            }
        }
        if (r == N) {
            for (size_t k = 0U; k <= r; ++k)
                total += cur[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return total;
}
