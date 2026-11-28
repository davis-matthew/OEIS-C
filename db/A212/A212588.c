/*
 * A212588  Duplicate of A164392.
 * https://oeis.org/A212588
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = a(n-1) + a(n-2) + a(n-4) + 1 for n >= 4; a(0)=1, a(1)=2,
 *            a(2)=4, a(3)=8 (duplicate of A164392)
 * Range:     i8 n <= 7, i16 n <= 17, i32 n <= 18, i64 n <= 18, i128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 4) {
        return (seq_t)1 << (unsigned)n;
    }
    seq_t p0 = 8, p1 = 4, p2 = 2, p3 = 1; /* a(i-1), a(i-2), a(i-3), a(i-4) */
    seq_t cur = p0;
    for (idx_t i = 4; i <= n; ++i) {
        cur = p0 + p1 + p3 + 1;
        p3 = p2;
        p2 = p1;
        p1 = p0;
        p0 = cur;
    }
    return cur;
}
