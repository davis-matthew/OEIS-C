/*
 * A181121  As n increases, the reciprocal of a(n) = asymptotic fraction of
 *          positive integers whose longest string of consecutive divisors is
 *          A181062(n).
 * https://oeis.org/A181121
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A051451(n) * A025473(n+1)/(A025473(n+1)-1), where
 *            A051451(n) = lcm(1..x), x = n-th prime power (1,2,3,4,5,7,...)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A181121_is_prime(uint64_t m) {
    if (m < 2) return false;
    for (uint64_t d = 2; d * d <= m; d++)
        if (m % d == 0) return false;
    return true;
}

/* returns prime root p if m = p^k (k>=1), else 0; m>=2 */
static uint64_t A181121_root(uint64_t m) {
    uint64_t p = 0;
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % d == 0) { p = d; break; }
    }
    if (p == 0) return m;
    while (m % p == 0) m /= p;
    return m == 1 ? p : 0;
}

static seq_t A181121_gcd(seq_t a, seq_t b) {
    while (b != 0) {
        seq_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

seq_t a(idx_t n) {
    uint64_t cnt = 1, m = 1;
    uint64_t x = 1, q = 1;
    if (n == 1) x = 1;
    while (cnt < (uint64_t)n + 1) {
        m++;
        uint64_t r = A181121_root(m);
        if (r) {
            cnt++;
            if (cnt == (uint64_t)n) x = m;
            if (cnt == (uint64_t)n + 1) q = r;
        }
    }
    seq_t L = 1;
    for (uint64_t p = 2; p <= x; p++) {
        if (!A181121_is_prime(p)) continue;
        uint64_t pw = p;
        while (pw * p <= x) pw *= p;
        L *= (seq_t)pw;
    }
    seq_t qm = (seq_t)(q - 1);
    seq_t g = A181121_gcd(L, qm);
    return L / g * (seq_t)q / (qm / g);
}
