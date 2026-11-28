/*
 * A182256  a(n) = 2^n - 2*n*A000048(n).
 * https://oeis.org/A182256
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^n - Sum_{odd d divides n} mu(d)*2^(n/d) for n >= 1
 *            (equivalently 2^n - 2*n*A000048(n)), a(0) = 1
 * Range:     u8 n <= 23, u16 n <= 47, u32 n <= 95, u64 n <= 191,
 *            u128 n <= 383, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A182256_pow2(unsigned long long k)
{
    seq_t r = 1;
    unsigned long long i;
    for (i = 0; i < k; i++) r = r + r;
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    unsigned long long primes[64];
    int np = 0;
    unsigned long long m = (unsigned long long)n;
    while ((m & 1ULL) == 0) m >>= 1;
    for (unsigned long long p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            primes[np++] = p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) primes[np++] = m;

    seq_t pos = 0, neg = 0;
    for (unsigned long long mask = 0; mask < (1ULL << np); mask++) {
        unsigned long long d = 1;
        int bits = 0;
        for (int i = 0; i < np; i++) {
            if (mask & (1ULL << i)) {
                d *= primes[i];
                bits++;
            }
        }
        seq_t t = A182256_pow2((unsigned long long)n / d);
        if (bits & 1) neg += t;
        else pos += t;
    }

    seq_t res = A182256_pow2((unsigned long long)n);
    res = res - pos;
    res = res + neg;
    return res;
}
