/*
 * A380266  a(n) is the numerator of the mean value of A051904(k) at the range
 *          k = 1..n.
 * https://oeis.org/A380266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, frac
 * Formula:   a(n) = numerator((Sum_{k=1..n} A051904(k))/n), A051904(k) =
 *            minimal exponent in the prime factorization of k, A051904(1)=0
 * Range:     u8 n <= 215, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A380266_minexp(idx_t n)
{
    if (n == 1)
        return 0;
    idx_t min_exp = 0;
    idx_t temp = n;
    if ((temp & 1) == 0) {
        idx_t e = 0;
        while ((temp & 1) == 0) {
            temp >>= 1;
            ++e;
        }
        min_exp = e;
    }
    for (idx_t p = 3; (unsigned __int128)p * p <= temp; p += 2) {
        if (temp % p == 0) {
            idx_t e = 0;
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

static idx_t A380266_gcd(idx_t x, idx_t y)
{
    while (y) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t s = 0;
    for (idx_t k = 1; k <= n; k++)
        s += A380266_minexp(k);
    idx_t g = A380266_gcd(s, n);
    return (seq_t)(s / g);
}
