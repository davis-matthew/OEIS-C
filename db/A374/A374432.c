/*
 * A374432  Row sums of A374433.
 * https://oeis.org/A374432
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A374433(n,k) = 1 + Sum_{k=1..n}
 *            rad(gcd(n,k)) for n >= 1, a(0) = 1
 * Range:     u8 n <= 59, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A374432_gcd(idx_t x, idx_t y) {
    while (y) { idx_t t = x % y; x = y; y = t; }
    return x;
}

static idx_t A374432_rad(idx_t m) {
    idx_t r = 1;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            r *= p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) r *= m;
    return r;
}

seq_t a(idx_t n) {
    seq_t s = 1;
    if (n == 0) return s;
    for (idx_t k = 1; k <= n; k++) {
        s += (seq_t)A374432_rad(A374432_gcd(n, k));
    }
    return s;
}
