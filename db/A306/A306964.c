/*
 * A306964  Trajectory of 2 under repeated application of x -> A306958(x).
 * https://oeis.org/A306964
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 2, a(n+1) = A306958(a(n)), where A306958(x) = Sum_{digits
 *            d of x} d!*binomial(10,d); the orbit is in the 4-cycle from
 *            a(15) on, so n is reduced mod 4 after that
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A306958_step(uint64_t x)
{
    static const uint64_t contrib[10] = {
        1ULL, 10ULL, 90ULL, 720ULL, 5040ULL, 30240ULL,
        151200ULL, 604800ULL, 1814400ULL, 3628800ULL
    };
    uint64_t r = 0;
    if (x == 0) return contrib[0];
    while (x > 0) {
        r += contrib[x % 10];
        x /= 10;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t x = 2ULL;
    idx_t steps = n - 1;
    idx_t i;
    if (steps > 14) {
        steps = 14 + (steps - 14) % 4;
    }
    for (i = 0; i < steps; i++)
        x = A306958_step(x);
    return (seq_t)x;
}
