/*
 * A122388  A122385(n)^2 mod n.
 * https://oeis.org/A122388
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A122385(n)^2 mod n, where A122385(n) is the smallest m
 *            with (n^2 mod m) = (m^2 mod n); computed by linear search over m
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A122385_m(idx_t n)
{
    for (idx_t m = 1; m <= n; ++m) {
        idx_t r1 = (n * n) % m;
        idx_t r2 = (m * m) % n;
        if (r1 == r2)
            return m;
    }
    return n;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    idx_t m = A122385_m(n);
    idx_t r = (m * m) % n;
    return (seq_t)r;
}
