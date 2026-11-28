/*
 * A177462  Smallest k such that A000125(n)+k and A000125(n)-k are both prime.
 * https://oeis.org/A177462
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>=1 with A000125(n)-k and A000125(n)+k both prime,
 *            A000125(n) = C(n+1,3)+n+1; found by search
 * Range:     u8 n <= 11, u16 n <= 73, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A000125_a(idx_t n)
{
    idx_t x, y, z;
    seq_t r;
    if (n < 2)
        return (seq_t)n + 1;
    x = n + 1;
    y = n;
    z = n - 1;
    if (x % 2 == 0) x /= 2; else y /= 2;
    if (x % 3 == 0) x /= 3;
    else if (y % 3 == 0) y /= 3;
    else z /= 3;
    r = (seq_t)x;
    r *= (seq_t)y;
    r *= (seq_t)z;
    r += (seq_t)n;
    r += 1;
    return r;
}

static bool a177462_isprime(seq_t m)
{
    seq_t d;
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0) return false;
    if (m % 3 == 0) return false;
    for (d = 5; d <= m / d; d += 6) {
        if (m % d == 0) return false;
        if (m % (d + 2) == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    seq_t v = A000125_a(n);
    seq_t k;
    for (k = 1; k + 2 <= v; k++) {
        if (a177462_isprime(v - k) && a177462_isprime(v + k))
            return k;
    }
    return 0;
}
