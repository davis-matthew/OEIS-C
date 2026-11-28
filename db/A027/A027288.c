/*
 * A027288  a(n) = Sum_{k=0..floor(n/2)} T(n,k) * T(n,k+1), with T given by
 *          A026009.
 * https://oeis.org/A027288
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor((n+1)/2)} T(n+1,k)*T(n+1,k+1), with T =
 *            A026009 rows (T(m,0)=1, T(1,1)=1, T(m,k)=T(m-1,k-1)+T(m-1,k) for
 *            1<=k<=floor((m+1)/2), T(m,m/2+1)=T(m-1,m/2) for even m);
 *            computed row by row in place
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 17, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n + 1;
    idx_t size = m / 2 + 4;
    seq_t *t = mem_new(seq_t, (size_t)size);
    t[0] = 1;
    for (idx_t i = 1; i <= m; ++i) {
        if ((i & 1) == 0)
            t[i / 2 + 1] = t[i / 2];
        for (idx_t j = (i + 1) / 2; j >= 1; --j)
            t[j] = t[j] + t[j - 1];
    }
    seq_t s = 0;
    for (idx_t k = 0; k <= m / 2; ++k)
        s += t[k] * t[k + 1];
    mem_free(t);
    return s;
}
