/*
 * A323885  Sum of A001511 and its Dirichlet inverse.
 * https://oeis.org/A323885
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001511(n) + A092673(n), where A001511(n) = 1 + v2(n) and
 *            A092673(n) = mu(n) - mu(n/2) (mu(n/2) = 0 for odd n)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* SHARED_HELPER: Moebius function by trial division, returned as a native int */
static int mu_small(uint64_t m) {
    int r = 1;
    if (m == 0) return 0;
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % d == 0) {
            m /= d;
            if (m % d == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

seq_t a(idx_t n) {
    long long v = 1;
    uint64_t m = (uint64_t)n;
    while ((m & 1) == 0) {
        v++;
        m >>= 1;
    }
    long long mu_n = mu_small((uint64_t)n);
    long long mu_h = 0;
    if ((n & 1) == 0) mu_h = mu_small((uint64_t)(n / 2));
    long long r = v + mu_n - mu_h;
    return (seq_t)r;
}
