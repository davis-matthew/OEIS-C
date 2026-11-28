/*
 * A297367  Numerators of fraction whose denominator is defined in A303612.
 * https://oeis.org/A297367
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, frac, easy
 * Formula:   a(n) = numerator of the fraction with least denominator d
 *            (A303612(n)) in the interval defined by banker's rounding of r*k
 *            = n, k=10^digits(n); found by incremental search over d
 * Range:     u8 n <= 12, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    seq_t k = 1;
    idx_t t = n;
    while (t > 0) { k *= 10; t /= 10; }
    seq_t denom2k = k * 2;
    seq_t nn = (seq_t)n;
    seq_t numlow = nn * 2 - 1;
    seq_t numhigh = nn * 2 + 1;
    bool even = ((n & 1) == 0);

    for (seq_t d = 1; ; ++d) {
        seq_t pl = numlow * d;
        seq_t ph = numhigh * d;
        seq_t lower, upper;
        if (even) {
            lower = (pl + denom2k - 1) / denom2k;
            upper = ph / denom2k;
        } else {
            lower = pl / denom2k + 1;
            upper = (ph - 1) / denom2k;
        }
        if (upper > d) upper = d;
        if (lower <= upper) return lower;
    }
}
