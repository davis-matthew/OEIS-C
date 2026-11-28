/*
 * A374197  a(n) is 1 if the minimum value of A017666 that it obtains among
 *          divisors of n larger than 1 is 1, otherwise 0. By convention a(1)
 *          = 1.
 * https://oeis.org/A374197
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if some divisor d>1 of n has d | sigma(d) (d
 *            multiply-perfect, A007691), else 0; a(1)=1. Computed by divisor
 *            enumeration
 * Range:     u8 n <= 216, u16 n <= 57336, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A374197_sigma_of(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d)
                sum += (seq_t)d2;
        }
    }
    return sum;
}

static bool A374197_mp(idx_t d)
{
    seq_t s = A374197_sigma_of(d);
    return (s % (seq_t)d) == (seq_t)0;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            if (d > 1 && A374197_mp(d)) return (seq_t)1;
            idx_t d2 = n / d;
            if (d2 != d && d2 > 1 && A374197_mp(d2)) return (seq_t)1;
        }
    }
    return (seq_t)0;
}
