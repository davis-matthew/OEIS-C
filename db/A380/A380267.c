/*
 * A380267  a(n) is the denominator of the mean value of A051904(k) at the
 *          range k = 1..n.
 * https://oeis.org/A380267
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, frac
 * Formula:   a(n) = denominator((Sum_{k=1..n} A051904(k))/n), i.e. n/gcd(S,n)
 *            with S = Sum_{k=1..n} A051904(k)
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static unsigned A380267_minexp(idx_t n)
{
    if (n == 1)
        return 0;
    unsigned min_exp = 0;
    idx_t temp = n;
    if ((temp & 1) == 0) {
        unsigned e = 0;
        while ((temp & 1) == 0) {
            temp >>= 1;
            ++e;
        }
        min_exp = e;
    }
    for (idx_t p = 3; p * p <= temp; p += 2) {
        if (temp % p == 0) {
            unsigned e = 0;
            while (temp % p == 0) {
                temp /= p;
                ++e;
            }
            if (min_exp == 0 || e < min_exp)
                min_exp = e;
        }
    }
    if (temp > 1) {
        if (min_exp == 0 || 1 < min_exp)
            min_exp = 1;
    }
    return min_exp;
}

seq_t a(idx_t n)
{
    idx_t s = 0;
    for (idx_t k = 2; k <= n; k++)
        s += A380267_minexp(k);
    idx_t x = n, y = s;
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return (seq_t)(n / x);
}
