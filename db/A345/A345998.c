/*
 * A345998  a(n) = m/gcd(m,n), where m = A344005(n).
 * https://oeis.org/A345998
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m/gcd(m,n), where m = A344005(n) = least m>0 with n |
 *            m*(m+1); computed by splitting n into coprime A*B (unitary
 *            divisors), m ≡ 0 mod A, m ≡ -1 mod B via CRT, taking the minimum
 * Range:     u8 n <= 256, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A345998_inv(uint64_t a, uint64_t mod)
{
    int64_t t = 0, nt = 1;
    int64_t r = (int64_t)mod, nr = (int64_t)(a % mod);
    while (nr != 0) {
        int64_t q = r / nr;
        int64_t tmp = t - q * nt; t = nt; nt = tmp;
        tmp = r - q * nr; r = nr; nr = tmp;
    }
    if (t < 0) t += (int64_t)mod;
    return (uint64_t)t;
}

static uint64_t A345998_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)1;
    uint64_t pp[64];
    int k = 0;
    uint64_t temp = N;
    for (uint64_t p = 2; p * p <= temp; p += (p == 2 ? 1 : 2)) {
        if (temp % p == 0) {
            uint64_t pw = 1;
            while (temp % p == 0) { temp /= p; pw *= p; }
            pp[k++] = pw;
        }
    }
    if (temp > 1) pp[k++] = temp;

    uint64_t best = N;
    uint64_t subsets = (uint64_t)1 << k;
    for (uint64_t mask = 0; mask < subsets; ++mask) {
        uint64_t A = 1;
        for (int i = 0; i < k; ++i)
            if (mask & ((uint64_t)1 << i)) A *= pp[i];
        uint64_t B = N / A;
        uint64_t m;
        if (B == 1) {
            m = N;
        } else {
            uint64_t t = ((B - 1) * A345998_inv(A % B, B)) % B;
            m = A * t;
            if (m == 0) m = N;
        }
        if (m < best) best = m;
    }
    uint64_t g = A345998_gcd(best, N);
    return (seq_t)(best / g);
}
