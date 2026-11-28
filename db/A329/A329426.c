/*
 * A329426  Number of non-isomorphic directed graphs where every vertex has
 *          outdegree 1, and no self-loops.
 * https://oeis.org/A329426
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + A056542(n-1) + Sum_{i=2..floor(n/2)} a(i)*a(n-i), *
 *            where A056542(1) = 0, A056542(k) = k*A056542(k-1) + 1; a(2) = 1
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 13, u64 n <= 21, u128 n <= 35,
 *            big any n
 * Validated: full, pass, 99 terms through n = 100 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    long long N = (long long)n;

    seq_t *v = mem_new(seq_t, N + 1);
    if (v == NULL) abort();

    seq_t h = (seq_t)0; /* A056542(m-1) while computing v[m] */
    for (long long m = 2; m <= N; m++) {
        /* h currently A056542(m-2) for m>2; update to A056542(m-1) */
        if (m == 2) {
            h = (seq_t)0;           /* A056542(1) = 0 */
        } else {
            h = (seq_t)(m - 1) * h + (seq_t)1;
        }
        seq_t s = (seq_t)1 + h;
        for (long long i = 2; i <= m / 2; i++)
            s += v[i] * v[m - i];
        v[m] = s;
    }

    seq_t res = v[N];
    mem_free(v);
    return res;
}
