/*
 * A026307  a(n) = T(n,[ n/2 ]), where T is the array in A026300.
 * https://oeis.org/A026307
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), where T is the Motzkin triangle
 *            A026300: T(0,0)=1; T(n,k) = T(n-1,k-2) + T(n-1,k-1) + T(n-1,k),
 *            with out-of-range entries taken as 0 and T(n,0)=1
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 27, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)(n / 2);
    size_t N = (size_t)n;
    seq_t *v = mem_new(seq_t, m + 1);
    v[0] = 1;
    for (size_t i = 1; i <= N; ++i) {
        size_t top = (i < m) ? i : m;
        for (size_t k = top + 1; k-- > 0; ) {
            seq_t s = v[k];
            if (k >= 1) s += v[k - 1];
            if (k >= 2) s += v[k - 2];
            v[k] = s;
        }
    }
    seq_t r = v[m];
    mem_free(v);
    return r;
}
