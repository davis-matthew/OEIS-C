/*
 * A026694  T(2n,n-1), T given by A026692.
 * https://oeis.org/A026694
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-1), T = A026692: T(m,0)=T(m,m)=1; for m>=2,
 *            1<=k<=m-1: T(m,k)=T(m-1,k-1)+T(m-1,k)+T(m-2,k-1) if k or m-k is
 *            2h with 1<=h<=floor(m/4), else T(m,k)=T(m-1,k-1)+T(m-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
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
    if (n < 1U)
        return (seq_t)0;
    size_t N = (size_t)(2U * n);
    size_t target = (size_t)(n - 1U);
    size_t w = N + 2U;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *c = mem_new(seq_t, w);
    seq_t result = (seq_t)0;

    for (size_t r = 0; r <= N; ++r) {
        c[0] = (seq_t)1;
        c[r] = (seq_t)1;
        if (r >= 2U) {
            size_t limit = r / 4U;
            for (size_t k = 1U; k < r; ++k) {
                bool inc = false;
                if ((k & 1U) == 0U) {
                    size_t h = k / 2U;
                    if (h >= 1U && h <= limit)
                        inc = true;
                }
                size_t m = r - k;
                if ((m & 1U) == 0U) {
                    size_t h = m / 2U;
                    if (h >= 1U && h <= limit)
                        inc = true;
                }
                seq_t v = p1[k - 1U] + p1[k];
                if (inc)
                    v = v + p2[k - 1U];
                c[k] = v;
            }
        }
        if (r == N) {
            result = c[target];
            break;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = c;
        c = t;
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(c);
    return result;
}
