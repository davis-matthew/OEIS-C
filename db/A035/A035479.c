/*
 * A035479  (-1)sigma sequence: a(n) = (-1)sigma(a(n-1)), where if
 *          (-1)sigma(k) = A049060(k) and a(1) = 624.
 * https://oeis.org/A035479
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A049060(a(n-1)), a(1) = 624, where A049060(k) =
 *            (-1)^omega(k)*Sum_{d|k} d*(-1)^omega(d) (multiplicative:
 *            A049060(p^e) = (p^(e+1)-1)/(p-1) - 2). The orbit enters the
 *            cycle 780, 480, 488 at n = 9, so n is reduced mod 3 for large n
 * Range:     u8 none, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A049060_val(uint64_t n)
{
    if (n == 1) return 1;
    uint64_t m = n;
    uint64_t result = 1;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            uint64_t pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= p;
            }
            result *= (pw * p - 1) / (p - 1) - 2;
        }
    }
    if (m > 1) {
        result *= (m * m - 1) / (m - 1) - 2;
    }
    return result;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    if (k > 12) k = 9 + (k - 9) % 3;
    uint64_t v = 624;
    for (uint64_t i = 1; i < k; ++i) v = A049060_val(v);
    return (seq_t)v;
}
