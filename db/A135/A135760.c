/*
 * A135760  Least number in A001764 divisible by 3^n: a(n) = A001764(3^n-1).
 * https://oeis.org/A135760
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001764(3^n-1), where A001764(m) =
 *            binomial(3*m,m)/(2*m+1), computed by
 *            a(m)=a(m-1)*3*(3m-1)*(3m-2)/(2m*(2m+1)), A001764(0)=1
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 2, u64 n <= 3, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 4 (2026-11-21)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"

static seq_t A001764_a(idx_t n)
{
    seq_t r = 1;
    idx_t k;
    for (k = 1; k <= n; k++) {
        uint64_t num = (uint64_t)3 * (3 * k - 1) * (3 * k - 2);
        uint64_t den = (uint64_t)2 * k * (2 * k + 1);
        uint64_t g = gcd_u64(num, den);
        num /= g;
        den /= g;
        r /= (seq_t)den;
        r *= (seq_t)num;
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t m = 1, i;
    for (i = 0; i < n; i++) m *= 3;
    m -= 1;
    return A001764_a(m);
}
