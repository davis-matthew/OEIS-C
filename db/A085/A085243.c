/*
 * A085243  a(n) = A085238(n+1) - A085238(n).
 * https://oeis.org/A085243
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A085238(n+2) - A085238(n+1), with A085238 the exponents
 *            of the merged sorted powers of 2 and 3, offset 1 (merge computed
 *            by comparing i*log 2 with j*log 3)
 * Range:     i8 n <= 74, i16 n <= 74, i32 n <= 74, i64 n <= 74, i128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdint.h>

static long long A085238_a(idx_t n)
{
    if (n <= 1u)
        return 0;

    const double ln2 = log(2.0);
    const double ln3 = log(3.0);

    idx_t i = 1;
    idx_t j = 1;
    idx_t cnt = 1;

    while (cnt < n) {
        double v2 = (double)i * ln2;
        double v3 = (double)j * ln3;

        if (v2 <= v3) {
            ++cnt;
            if (cnt == n)
                return (long long)i;
            ++i;
        } else {
            ++cnt;
            if (cnt == n)
                return (long long)j;
            ++j;
        }
    }
    return 0;
}

seq_t a(idx_t n)
{
    long long hi = A085238_a(n + 2);
    long long lo = A085238_a(n + 1);
    return (seq_t)(hi - lo);
}
