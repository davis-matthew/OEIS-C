/*
 * A145738  a(n) = squarefree part of A145609(n).
 * https://oeis.org/A145738
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = squarefree part of A145609(n), where A145609(n) =
 *            numerator of H_{2n} = Sum_{k=1..2n} 1/k; the squarefree part is
 *            found by trial division
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 12, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"

static inline seq_t A145738_mul_small(seq_t x, unsigned int m)
{
    if (sizeof(seq_t) <= 8) {
        unsigned __int128 res = (unsigned __int128)x * m;
        return (seq_t)res;
    } else {
        return x * m;
    }
}

static seq_t A145609_a(idx_t n)
{
    idx_t m = n + n;
    seq_t num = 0;
    seq_t den = 1;
    for (idx_t k = 1; k <= m; ++k)
    {
        seq_t g  = gcd(den, (seq_t)k);
        seq_t t1 = (seq_t)k / g;
        seq_t t2 = den / g;
        seq_t new_den = A145738_mul_small(t2, (unsigned)k);
        seq_t prod    = A145738_mul_small(num, (unsigned)t1);
        seq_t new_num = prod + t2;
        seq_t gg = gcd(new_num, new_den);
        num = new_num / gg;
        den = new_den / gg;
    }
    return num;
}

static seq_t A145738_isqrt(seq_t m)
{
    if (m < 2) return m;
    seq_t x = m / 2 + 1;
    for (;;) {
        seq_t y = (x + m / x) / 2;
        if (y >= x) break;
        x = y;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t m = A145609_a(n);
    seq_t res = 1;
    const unsigned LIMIT = 3000000u;   /* LIMIT^3 > 2^64 */
    bool broke = false;
    unsigned d = 2;
    while (d <= LIMIT)
    {
        seq_t q = m / d;
        if (q < d) { broke = true; break; }
        if (m - q * d == 0) {
            int e = 0;
            while (m % d == 0) { m /= d; ++e; }
            if (e & 1) res *= d;
        }
        d += (d == 2) ? 1u : 2u;
    }
    if (m > 1) {
        if (broke) {
            res *= m;   /* remaining m is prime */
        } else {
            seq_t s = A145738_isqrt(m);
            if (s * s != m) res *= m;
        }
    }
    return res;
}
