/*
 * A187484  Rank transform of the sequence A004526=(0,0,1,1,2,2,3,3,4,4,...);
 *          complement of A187475.
 * https://oeis.org/A187484
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + #{i < n : a(i) < floor((n-1)/2)}, rank transform of
 *            floor((n-1)/2); a(1) = 1
 * Range:     u8 n <= 96, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t *r = mem_new(seq_t, (size_t)(n + 1));
    if (!r) return 0;

    size_t cursor = 1; /* first index with r[cursor] >= current threshold */
    for (idx_t i = 1; i <= n; ++i)
    {
        seq_t av = ((seq_t)i - 1) / 2;
        while (cursor < (size_t)i && r[cursor] < av)
            ++cursor;
        r[i] = (seq_t)i + (seq_t)(cursor - 1);
    }
    seq_t result = r[n];
    mem_free(r);
    return result;
}
