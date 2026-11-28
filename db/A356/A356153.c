/*
 * A356153  Denominator of n / the smallest positive k such that n divides
 *          k*A276086(k), where A276086 is primorial base exp-function.
 * https://oeis.org/A356153
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = A355944(n) / gcd(n, A355944(n)), where A355944(n) is the
 *            smallest k>=1 with n | k*A276086(k) (found by direct search, k
 *            <= n)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t a356153_mulmod(uint64_t x, uint64_t y, uint64_t m) {
    return (uint64_t)(((unsigned __int128)x * y) % m);
}

static uint64_t a356153_powmod(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = a356153_mulmod(r, b, m);
        b = a356153_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n) {
    static const uint64_t pr[15] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
    uint64_t P[15];
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)1;
    P[0] = 1;
    for (int i = 1; i < 15; ++i) P[i] = P[i-1] * pr[i-1];

    uint64_t kk = N;
    for (uint64_t k = 1; k <= N; ++k) {
        uint64_t acc = 1 % N;
        for (int i = 0; i < 15 && P[i] <= k; ++i) {
            uint64_t d = (k / P[i]) % pr[i];
            if (d) acc = a356153_mulmod(acc, a356153_powmod(pr[i], d, N), N);
        }
        if (a356153_mulmod(k % N, acc, N) == 0) { kk = k; break; }
    }
    uint64_t x = kk, y = N;
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return (seq_t)(kk / x);
}
