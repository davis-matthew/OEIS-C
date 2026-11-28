/*
 * A179930  a(n) = gcd(n, A001157(n)).
 * https://oeis.org/A179930
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n, sigma_2(n)), computed as gcd(n, sigma_2(n) mod n)
 *            with sigma_2 multiplicative, a(p^e) = 1 + p^2 + ... + p^(2e)
 * Range:     u8 n <= 259, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A179930_gcd(uint64_t a, uint64_t b) {
    while (b) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t m = N;
    unsigned __int128 mod = N;
    unsigned __int128 res = 1 % mod;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned __int128 psq = ((unsigned __int128)p * p) % mod;
            unsigned __int128 pw = 1 % mod;
            unsigned __int128 sum = 1 % mod;
            while (m % p == 0) {
                m /= p;
                pw = (pw * psq) % mod;
                sum = (sum + pw) % mod;
            }
            res = (res * sum) % mod;
        }
    }
    if (m > 1) {
        unsigned __int128 q = m % N;
        unsigned __int128 t = (1 + (q * q) % mod) % mod;
        res = (res * t) % mod;
    }
    uint64_t g = A179930_gcd(N, (uint64_t)res);
    return (seq_t)g;
}
