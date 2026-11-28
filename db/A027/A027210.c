/*
 * A027210  a(n) = Sum_{k=0..n-3} T(n,k) * T(n,k+3), with T given by A026725.
 * https://oeis.org/A027210
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-3} T(n,k)*T(n,k+3), with T(n,0)=T(n,n)=1 and,
 *            for 1<=k<=n-1, T(n,k) = T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n odd
 *            and k=(n-1)/2, else T(n-1,k-1)+T(n-1,k) (A026725)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    /* row 1 in p1, row 0 in p2 */
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;
    for (idx_t r = 2; r <= n; ++r) {
        cur[0] = 1;
        cur[r] = 1;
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
    /* p1 holds row n (for n>=1) */
    seq_t sum = 0;
    for (idx_t k = 0; k + 3 <= n; ++k)
        sum += p1[k] * p1[k + 3];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return sum;
}
