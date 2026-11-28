/*
 * A026992  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,k+1), with T given by A026692.
 * https://oeis.org/A026992
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,k+1), with T = A026692 (rows n
 *            >= 0): T(n,0)=T(n,n)=1; for n>=2, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) (+T(n-2,k-1) if k or n-k is 2h with
 *            1<=h<=floor(n/4))
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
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

    size_t N = (size_t)n;
    seq_t *pp = mem_new(seq_t, N + 2U);   /* row m-2 */
    seq_t *p  = mem_new(seq_t, N + 2U);   /* row m-1 */
    seq_t *c  = mem_new(seq_t, N + 2U);   /* row m   */

    pp[0] = (seq_t)1;                     /* row 0 */
    p[0] = (seq_t)1;                      /* row 1 */
    p[1] = (seq_t)1;

    for (size_t m = 2U; m <= N; ++m) {
        size_t limit = m / 4U;
        c[0] = (seq_t)1;
        c[m] = (seq_t)1;
        for (size_t k = 1U; k < m; ++k) {
            seq_t v = p[k - 1U] + p[k];
            bool include = false;
            if ((k & 1U) == 0U) {
                size_t h = k / 2U;
                if (h >= 1U && h <= limit)
                    include = true;
            }
            size_t d = m - k;
            if ((d & 1U) == 0U) {
                size_t h = d / 2U;
                if (h >= 1U && h <= limit)
                    include = true;
            }
            if (include)
                v += pp[k - 1U];
            c[k] = v;
        }
        seq_t *t = pp;
        pp = p;
        p = c;
        c = t;
    }

    /* p now holds row N */
    seq_t sum = (seq_t)0;
    for (size_t k = 0U; k < N; ++k)
        sum += p[k] * p[k + 1U];

    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return sum;
}
