/*
 * A122386  A122385(A122385(n)).
 * https://oeis.org/A122386
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A122385(A122385(n)), where A122385(n) = smallest m >= 1
 *            with (n^2 mod m) = (m^2 mod n); computed by linear search
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A122385_f(idx_t n)
{
    if (n == 0) return 0;
    for (idx_t m = 1; m <= n; ++m) {
        unsigned __int128 r1 = ((unsigned __int128)n * n) % m;
        unsigned __int128 r2 = ((unsigned __int128)m * m) % n;
        if (r1 == r2) return m;
    }
    return n;
}

seq_t a(idx_t n)
{
    return (seq_t)A122385_f(A122385_f(n));
}
