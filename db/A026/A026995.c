/*
 * A026995  a(n) = Sum_{k=0..n} (k+1) * A026692(n, k).
 * https://oeis.org/A026995
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*T(n,k), T = A026692 (T(n,0)=T(n,n)=1;
 *            T(n,k)=T(n-1,k-1)+T(n-1,k), plus T(n-2,k-1) if k or n-k is 2h,
 *            1<=h<=floor(n/4))
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 25, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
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
    seq_t result = (seq_t)0;

    for (size_t r = 0; r <= N; ++r) {
        cur[0] = (seq_t)1;
        cur[r] = (seq_t)1;
        if (r >= 2U) {
            size_t limit = r / 4U;
            for (size_t k = 1U; k < r; ++k) {
                seq_t v = p1[k - 1U] + p1[k];
                bool inc = false;
                if ((k & 1U) == 0U) {
                    size_t h = k / 2U;
                    if (h >= 1U && h <= limit) inc = true;
                }
                size_t m = r - k;
                if ((m & 1U) == 0U) {
                    size_t h = m / 2U;
                    if (h >= 1U && h <= limit) inc = true;
                }
                if (inc) v += p2[k - 1U];
                cur[k] = v;
            }
        }
        if (r == N) {
            for (size_t k = 0U; k <= N; ++k)
                result += (seq_t)(k + 1U) * cur[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
