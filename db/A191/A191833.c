/*
 * A191833  Least number k such that k^k == k+1 (mod m), or 0 if no such k
 *          exists, where m = A007310(n).
 * https://oeis.org/A191833
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with k^k == k+1 (mod m), m = A007310(n) =
 *            3n-1-(n mod 2); 0 if none. Computed by a search over k up to one
 *            full period of k^k mod m (about lcm(m, lambda(m)))
 * Range:     u8 n <= 21, u16 n <= 1108, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A191833_pm(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = (r * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return r;
}

static uint64_t A191833_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    uint64_t m = 3 * (uint64_t)n - 1 - (n & 1);
    uint64_t lam = 1, t = m, p;
    for (p = 2; p <= t / p; p++) {
        if (t % p == 0) {
            uint64_t l = p - 1;
            int e = 0;
            while (t % p == 0) { t /= p; e++; }
            if (p == 2 && e >= 3) l = (uint64_t)1 << (e - 2);
            else if (p == 2) l = (e == 2) ? 2 : 1;
            else {
                int i;
                for (i = 1; i < e; i++) l *= p;
            }
            lam = lam / A191833_gcd(lam, l) * l;
        }
    }
    if (t > 1) {
        uint64_t l = t - 1;
        lam = lam / A191833_gcd(lam, l) * l;
    }
    uint64_t period = m / A191833_gcd(m, lam) * lam;
    uint64_t limit = period + 64;
    uint64_t k;
    for (k = 1; k <= limit; k++) {
        if (A191833_pm(k, k, m) == (k + 1) % m)
            return (seq_t)k;
    }
    return (seq_t)0;
}
