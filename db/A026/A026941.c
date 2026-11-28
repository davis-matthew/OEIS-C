/*
 * A026941  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026300.
 * https://oeis.org/A026941
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), with T the Motzkin
 *            triangle A026300: T(n,0)=1,
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for 1<=k<=n-1,
 *            T(n,n)=T(n-1,n-2)+T(n-1,n-1), T(1,0)=T(1,1)=1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *prev = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    prev[0] = 1;
    prev[1] = 1; /* row 1 */
    for (size_t m = 2; m <= N; ++m) {
        cur[0] = 1;
        for (size_t k = 1; k < m; ++k) {
            seq_t s = prev[k - 1] + prev[k];
            if (k >= 2) s += prev[k - 2];
            cur[k] = s;
        }
        cur[m] = prev[m - 1] + prev[m - 2];
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = 0;
    for (size_t k = 0; k + 2 <= N; ++k)
        res += prev[k] * prev[k + 2];
    mem_free(prev);
    mem_free(cur);
    return res;
}
