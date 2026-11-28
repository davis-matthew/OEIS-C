/*
 * A284440  Smallest number k such that A049559(k) / A187730(k) = n.
 * https://oeis.org/A284440
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest k with gcd(k-1, phi(k)) / gcd(k-1, lambda(k)) =
 *            n. Computed by search: for each prime q | n the q-part of the
 *            ratio is min(v_q(k-1), S) - min(v_q(k-1), M), where S and M are
 *            the sum and the maximum of v_q(p-1) over the primes p | k. That
 *            part is positive only when v_q(k-1) >= M +...
 * Range:     u8 n <= 4, u16 n <= 12, u32 n <= 256, u64 n <= 450,
 *            u128 n <= 450, big any n
 * Validated: full, pass, 450 terms through n = 450 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

static uint64_t A284440_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

/* ratio gcd(k-1, phi(k)) / gcd(k-1, lambda(k)) for k >= 2 */
static uint64_t A284440_ratio(uint64_t k)
{
    uint64_t pr[64], ex[64];
    size_t cnt = 0, i;
    uint64_t phi = 1, lam = 1;
    factor_u64(k, pr, ex, &cnt);
    if (cnt == 1 && ex[0] == 1) return 1; /* prime */
    for (i = 0; i < cnt; i++) {
        uint64_t p = pr[i], e = ex[i], pe = 1, j;
        for (j = 1; j < e; j++) pe *= p;
        uint64_t ph = pe * (p - 1);
        uint64_t lp = ph;
        if (p == 2 && e >= 3) lp = ph / 2;
        phi *= ph;
        lam = (lam / A284440_gcd(lam, lp)) * lp;
    }
    uint64_t g1 = A284440_gcd(k - 1, phi);
    uint64_t g2 = A284440_gcd(k - 1, lam);
    return g1 / g2;
}

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n;
    if (t <= 1) return (seq_t)1;

    /* L = n * rad(n) */
    uint64_t rad = 1, m = t, p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            rad *= p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) rad *= m;
    uint64_t L = t * rad;

    uint64_t k;
    for (k = 1 + L;; k += L) {
        if (A284440_ratio(k) == t) return (seq_t)k;
    }
}
