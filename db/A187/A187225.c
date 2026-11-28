/*
 * A187225  Complement of A187224.
 * https://oeis.org/A187225
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   complement of A187224, the rank transform of floor(3n/2).
 *            Compute r = A187224 recursively (r(1)=1, r(i)=r(i-1)+#{j<i:
 *            r(j)<floor(3i/2)}+1), find the least j with r(j)-j >= n, then
 *            a(n) = n + j - 1
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t cap = (size_t)n + 16;
    seq_t *r = mem_new(seq_t, cap + 1);
    if (!r) return 0;
    r[1] = 1;
    size_t cursor = 1;
    size_t i = 1;
    seq_t target = (seq_t)n;
    while (!((r[i] - (seq_t)i) >= target))
    {
        ++i;
        if (i > cap)
        {
            cap *= 2;
            r = mem_resize(seq_t, r, cap + 1);
            if (!r) return 0;
        }
        seq_t a_curr = (seq_t)i * 3 / 2;
        seq_t count = 0;
        while (cursor <= i - 1 && r[cursor] < a_curr)
        {
            ++count;
            ++cursor;
        }
        r[i] = r[i - 1] + count + 1;
    }
    seq_t result = (seq_t)n + (seq_t)(i - 1);
    mem_free(r);
    return result;
}
