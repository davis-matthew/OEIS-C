/*
 * A027211  a(n) = Sum_{k=0..n} (k+1) * A026725(n, k).
 * https://oeis.org/A027211
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*T(n,k), where T = A026725:
 *            T(n,0)=T(n,n)=1; for n>=2, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n odd and k=(n-1)/2,
 *            else T(n,k)=T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 12, u32 n <= 26, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 1;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    p1[0] = (seq_t)1;   /* row 0 */
    for (idx_t r = 1; r <= n; ++r) {
        cur[0] = (seq_t)1;
        cur[r] = (seq_t)1;
        for (idx_t k = 1; k < r; ++k) {
            if ((r & 1U) && k == (r - 1) / 2)
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t sum = (seq_t)0;
    for (idx_t k = 0; k <= n; ++k)
        sum += ((seq_t)k + 1) * p1[k];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return sum;
}
