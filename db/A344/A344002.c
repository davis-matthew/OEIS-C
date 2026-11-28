/*
 * A344002  Erroneous version of A077868 (if initial 0 is ignored).
 * https://oeis.org/A344002
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(0)=0; a(n) = A077868(n-1) for 1<=n<=8; a(n) = A077868(n-1) -
 *            10 for n>=9, where A077868(m) = 1 + A077868(m-1) + A077868(m-3),
 *            A077868(0)=1, A077868(1)=2, A077868(2)=3
 * Range:     i8 n <= 12, i16 n <= 12, i32 n <= 12, i64 n <= 12, i128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A077868_a(idx_t n)
{
    seq_t x0 = (seq_t)1, x1 = (seq_t)2, x2 = (seq_t)3;
    if (n == 0) return x0;
    if (n == 1) return x1;
    if (n == 2) return x2;
    for (idx_t i = 3; i <= n; ++i) {
        seq_t t = (seq_t)1 + x2 + x0;
        x0 = x1;
        x1 = x2;
        x2 = t;
    }
    return x2;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t v = A077868_a(n - 1);
    if (n >= 9) v = v - (seq_t)10;
    return v;
}
