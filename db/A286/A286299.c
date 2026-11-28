/*
 * A286299  First differences of A286298.
 * https://oeis.org/A286299
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A034947(n+1), doubled when n+1 is a power of 2 and n+1 >=
 *            2 (checked against the listed terms; offset shifted by 1 from
 *            the entry's formula)
 * Range:     i8 n <= 65, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A034947_a(idx_t n)
{
    while ((n & 1ULL) == 0ULL)
        n >>= 1;
    if ((n % 4ULL) == 1ULL)
        return (seq_t)1;
    return (seq_t)-1;
}

seq_t a(idx_t n)
{
    idx_t m = n + 1;
    seq_t v = A034947_a(m);
    if (m >= 2 && (m & (m - 1)) == 0)
        v = v * 2;
    return v;
}
