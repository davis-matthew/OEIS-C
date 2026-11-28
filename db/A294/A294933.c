/*
 * A294933  Compound filter related to base-3 expansion of the exponents in
 *          prime factorization of n: a(n) = P(A294932(n), A294931(n)), where
 *          P(n,k) is sequence A000027 used as a pairing function.
 * https://oeis.org/A294933
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = P(x,y) = (2 + (x+y)^2 - x - 3*y)/2, with x = A294932(n),
 *            y = A294931(n); both multiplicative: a(p^e) = A019565(mask of
 *            base-3 digits of e equal to 2 (x) or 1 (y))
 * Range:     u8 n <= 239, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A294933_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static seq_t A294933_prod(uint64_t mask)
{
    seq_t r = 1;
    unsigned bit = 0;
    while (mask != 0 && bit < 64) {
        if (mask & 1ULL) r *= (seq_t)A294933_primes[bit];
        mask >>= 1;
        ++bit;
    }
    return r;
}

static void A294933_exp(uint64_t e, seq_t *x, seq_t *y)
{
    uint64_t mx = 0, my = 0;
    unsigned pos = 0;
    while (e > 0) {
        uint64_t d = e % 3;
        if (d == 2) mx |= (1ULL << pos);
        else if (d == 1) my |= (1ULL << pos);
        e /= 3;
        ++pos;
    }
    *x *= A294933_prod(mx);
    *y *= A294933_prod(my);
}

seq_t a(idx_t n)
{
    seq_t x = 1, y = 1;
    uint64_t m = (uint64_t)n;
    uint64_t p;
    for (p = 2; p <= m / p; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) {
                m /= p;
                ++e;
            }
            A294933_exp(e, &x, &y);
        }
    }
    if (m > 1) A294933_exp(1, &x, &y);

    seq_t s = x + y;
    seq_t tri;
    if (s % 2 == 0) tri = (s / 2) * (s - 1);
    else tri = s * ((s - 1) / 2);
    return tri - y + 1;
}
