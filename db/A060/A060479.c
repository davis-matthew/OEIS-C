/*
 * A060479  Number of orbits of length n in map whose periodic points come
 *          from A006954.
 * https://oeis.org/A060479
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (1/n) * Sum_{d|n} mu(d) * b(n/d), where b(m) =
 *            A006954(m+1) = product of primes p with (p-1) | 2m
 * Range:     u8 n <= 5, u16 n <= 17, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static int A060479_mu(idx_t m) {
    int r = 1;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

static seq_t A060479_b(idx_t m) {
    idx_t t = 2 * m;
    seq_t r = 1;
    for (idx_t d = 1; d * d <= t; d++) {
        if (t % d == 0) {
            if (is_prime_u64((uint64_t)(d + 1))) r *= (seq_t)(d + 1);
            idx_t d2 = t / d;
            if (d2 != d && is_prime_u64((uint64_t)(d2 + 1))) r *= (seq_t)(d2 + 1);
        }
    }
    return r;
}

static void A060479_term(idx_t n, idx_t d, seq_t *pos, seq_t *neg) {
    int mu = A060479_mu(d);
    if (mu == 0) return;
    seq_t v = A060479_b(n / d);
    if (mu > 0) *pos += v; else *neg += v;
}

seq_t a(idx_t n) {
    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            A060479_term(n, d, &pos, &neg);
            idx_t d2 = n / d;
            if (d2 != d) A060479_term(n, d2, &pos, &neg);
        }
    }
    return (pos - neg) / (seq_t)n;
}
