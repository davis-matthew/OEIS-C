/*
 * A047091  T(n,n), array T as in A047089.
 * https://oeis.org/A047091
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n), with T(0,y) = T(x,0) = 1 and T(x,y) = T(x-1,y) +
 *            (x == 2*y-1 ? 0 : T(x,y-1)) for x,y > 0 (array of A047089)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *c = mem_new(seq_t, (size_t)n + 1);
    if (!c) return (seq_t)0;
    for (idx_t y = 0; y <= n; ++y) c[y] = (seq_t)1;
    for (idx_t x = 1; x <= n; ++x) {
        for (idx_t y = 1; y <= n; ++y) {
            if (x != 2 * y - 1)
                c[y] = c[y] + c[y - 1];
        }
    }
    seq_t r = c[n];
    mem_free(c);
    return r;
}
