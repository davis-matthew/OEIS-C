/*
 * A153160  a(n) = A007916(n)^6.
 * https://oeis.org/A153160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007916(n)^6, where A007916(n) = least x with x - 1 -
 *            P(x) = n, P(x) = number of perfect powers in [2,x]; found by
 *            fixed-point iteration
 * Range:     u8 n <= 1, u16 n <= 4, u32 n <= 31, u64 n <= 1574,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A007916_pow_le(uint64_t r, int k, uint64_t x) {
    uint64_t p = 1;
    int i;
    for (i = 0; i < k; i++) {
        if (r != 0 && p > x / r) return false;
        p *= r;
    }
    return p <= x;
}

static uint64_t A007916_iroot(uint64_t x, int k) {
    uint64_t lo = 1, hi;
    if (x == 0) return 0;
    if (k >= 64) return 1;
    hi = ((uint64_t)1 << (64 / k + 1 > 63 ? 63 : 64 / k + 1));
    if (hi > x) hi = x;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (A007916_pow_le(mid, k, x)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

static int A007916_mobius_small(int k) {
    int m = 1, p;
    for (p = 2; p * p <= k; p++) {
        if (k % p == 0) {
            k /= p;
            if (k % p == 0) return 0;
            m = -m;
        }
    }
    if (k > 1) m = -m;
    return m;
}

static uint64_t A007916_perfect_powers_upto(uint64_t x) {
    int64_t s = 0;
    int k;
    for (k = 2; k < 64; k++) {
        uint64_t r;
        int mu;
        if (((uint64_t)1 << k) > x) break;
        mu = A007916_mobius_small(k);
        if (mu == 0) continue;
        r = A007916_iroot(x, k);
        s -= (int64_t)mu * (int64_t)(r - 1);
    }
    return (uint64_t)s;
}

static uint64_t A007916_a(uint64_t n) {
    uint64_t x = n + 1;
    for (;;) {
        uint64_t nx = n + 1 + A007916_perfect_powers_upto(x);
        if (nx == x) break;
        x = nx;
    }
    return x;
}

seq_t a(idx_t n) {
    seq_t r = (seq_t)A007916_a((uint64_t)n);
    seq_t r2 = r * r;
    return r2 * r2 * r2;
}
