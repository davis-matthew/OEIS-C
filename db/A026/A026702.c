/*
 * A026702  a(n) = Sum_{k=0..floor(n/2)} T(n-k, k), T given by A026692.
 * https://oeis.org/A026702
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), T given by A026692:
 *            T(m,0)=T(m,m)=1; for m>=2, 1<=k<=m-1:
 *            T(m,k)=T(m-1,k-1)+T(m-2,k-1)+T(m-1,k) if k or m-k is 2h,
 *            1<=h<=floor(m/4), else T(m,k)=T(m-1,k-1)+T(m-1,k). Computed with
 *            rolling rows, O(n^2)
 * Range:     u8 n <= 11, u16 n <= 21, u32 n <= 41, u64 n <= 82, u128 n <= 163,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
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
    size_t w = N + 2;
    seq_t *r2 = mem_new(seq_t, w); /* row m-2 */
    seq_t *r1 = mem_new(seq_t, w); /* row m-1 */
    seq_t *cur = mem_new(seq_t, w);
    seq_t sum = (seq_t)0;

    for (size_t m = 0; m <= N; ++m) {
        cur[0] = (seq_t)1;
        cur[m] = (seq_t)1;
        if (m >= 2) {
            size_t limit = m / 4;
            for (size_t k = 1; k < m; ++k) {
                seq_t v = r1[k - 1] + r1[k];
                bool inc = false;
                if ((k & 1) == 0 && k / 2 >= 1 && k / 2 <= limit)
                    inc = true;
                size_t d = m - k;
                if ((d & 1) == 0 && d / 2 >= 1 && d / 2 <= limit)
                    inc = true;
                if (inc)
                    v += r2[k - 1];
                cur[k] = v;
            }
        }
        /* diagonal term T(m, N-m) with 0 <= N-m <= m */
        if (m <= N && N - m <= m)
            sum += cur[N - m];

        seq_t *t = r2;
        r2 = r1;
        r1 = cur;
        cur = t;
    }

    mem_free(r2);
    mem_free(r1);
    mem_free(cur);
    return sum;
}
