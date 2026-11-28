/*
 * A331314  Dirichlet convolution of the identity function with the reduced
 *          totient function.
 * https://oeis.org/A331314
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} d*A002322(n/d), where A002322 is the Carmichael
 *            lambda function
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A331314_gcd(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static uint64_t A331314_lcm(uint64_t x, uint64_t y) {
    return x / A331314_gcd(x, y) * y;
}

static uint64_t A002322_a(uint64_t n) {
    uint64_t result = 1;
    if (n <= 1) return 1;
    if (n % 2 == 0) {
        uint64_t e = 0;
        while (n % 2 == 0) { n /= 2; e++; }
        uint64_t l2 = (e <= 2) ? ((uint64_t)1 << (e - 1)) : ((uint64_t)1 << (e - 2));
        result = A331314_lcm(result, l2);
    }
    for (uint64_t p = 3; p * p <= n; p += 2) {
        if (n % p == 0) {
            uint64_t lp = p - 1;
            n /= p;
            while (n % p == 0) { n /= p; lp *= p; }
            result = A331314_lcm(result, lp);
        }
    }
    if (n > 1) result = A331314_lcm(result, n - 1);
    return result;
}

seq_t a(idx_t n) {
    seq_t sum = 0;
    uint64_t N = (uint64_t)n;
    for (uint64_t d = 1; d <= N / d; d++) {
        if (N % d == 0) {
            uint64_t e = N / d;
            sum += (seq_t)d * (seq_t)A002322_a(e);
            if (d != e) sum += (seq_t)e * (seq_t)A002322_a(d);
        }
    }
    return sum;
}
