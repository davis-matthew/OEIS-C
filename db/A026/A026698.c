/*
 * A026698  a(n) = T(n,[ n/2 ]), T given by A026692.
 * https://oeis.org/A026698
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), T from A026692: T(n,0)=T(n,n)=1; for
 *            1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k or n-k is
 *            2h with 1<=h<=floor(n/4), else T(n,k)=T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 30, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2U)
        return (seq_t)1;

    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2U);
    seq_t *p1 = mem_new(seq_t, N + 2U);
    seq_t *cur = mem_new(seq_t, N + 2U);

    p2[0] = (seq_t)1;
    p1[0] = (seq_t)1;
    p1[1] = (seq_t)1;

    for (size_t m = 2U; m <= N; ++m) {
        size_t limit = m / 4U;
        cur[0] = (seq_t)1;
        cur[m] = (seq_t)1;
        for (size_t k = 1U; k < m; ++k) {
            seq_t v = p1[k - 1U] + p1[k];
            bool inc = false;
            if ((k & 1U) == 0U && k / 2U >= 1U && k / 2U <= limit)
                inc = true;
            size_t d = m - k;
            if ((d & 1U) == 0U && d / 2U >= 1U && d / 2U <= limit)
                inc = true;
            if (inc)
                v = v + p2[k - 1U];
            cur[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    seq_t res = p1[N / 2U];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
