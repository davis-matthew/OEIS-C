/*
 * A161416  Partial sums of A056737.
 * https://oeis.org/A161416
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{x=1..n} (t(x) - d(x)), where d(x) is the largest
 *            divisor of x with d <= sqrt(x) and t(x) = x/d(x) (A056737);
 *            computed by direct search per x
 * Range:     u8 n <= 36, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt.h"

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t x = 1; x <= n; ++x) {
        idx_t d = isqrt(x);
        while (d > 1 && x % d != 0) --d;
        if (d == 0) d = 1;
        idx_t t = x / d;
        sum += (seq_t)(t - d);
    }
    return sum;
}
