/*
 * A026133  a(n) = T(n,[ n/2 ] - 1), where T is the array in A026120.
 * https://oeis.org/A026133
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2) - 1), T = A026120 (second differences of
 *            Motzkin triangle A026300); rows i>=2: T(i,0)=1, T(i,1)=i-1,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j), last entry =
 *            T(i-1,i-1)+T(i-1,i). Columns are stored shifted by +1, so a(n) =
 *            row n, array index floor(n/2); row 1 = 1,1,0
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 27, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)1;

    size_t N = (size_t)n;
    size_t cap = N + 3;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur  = mem_new(seq_t, cap);
    if (!prev || !cur)
        abort();

    /* row 1 */
    prev[0] = (seq_t)1;
    prev[1] = (seq_t)1;
    prev[2] = (seq_t)0;

    for (size_t i = 2; i <= N; ++i) {
        cur[0] = (seq_t)1;
        cur[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j) {
            seq_t c = (j < i + 1) ? prev[j] : (seq_t)0; /* prev row has indices 0..i */
            cur[j] = prev[j - 2] + prev[j - 1] + c;
        }
        cur[i + 1] = prev[i - 1] + prev[i];
        seq_t *t = prev; prev = cur; cur = t;
    }

    seq_t res = prev[N / 2];
    mem_free(prev);
    mem_free(cur);
    return res;
}
