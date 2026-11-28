/*
 * A344770  Ordinal transform of A011772.
 * https://oeis.org/A344770
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = #{k : 1<=k<=n, A011772(k) = A011772(n)}; A011772 computed
 *            via CRT over coprime splits of 2k=A*B (m=0 mod A, m=-1 mod B)
 * Range:     u8 n <= 34985, u16 n <= 35003, u32 n <= 34711, u64 n <= 34601,
 *            u128 n <= 34645, big n <= 34722
 * Validated: full, timeout, 34722 terms through n = 34722 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A344770_inv(uint64_t a, uint64_t mod)
{
    /* inverse of a modulo mod (gcd = 1), mod >= 1 */
    if (mod == 1) return 0;
    long long g0 = (long long)mod, g1 = (long long)(a % mod);
    long long x0 = 0, x1 = 1;
    while (g1 != 0) {
        long long q = g0 / g1, t;
        t = g0 - q * g1; g0 = g1; g1 = t;
        t = x0 - q * x1; x0 = x1; x1 = t;
    }
    if (x0 < 0) x0 += (long long)mod;
    return (uint64_t)x0;
}

static uint64_t A344770_s(uint64_t k)
{
    uint64_t N = 2 * k;
    uint64_t q[20];
    int c = 0;
    uint64_t r = N;
    for (uint64_t p = 2; p * p <= r; p++) {
        if (r % p == 0) {
            uint64_t pp = 1;
            while (r % p == 0) { r /= p; pp *= p; }
            q[c++] = pp;
        }
    }
    if (r > 1) q[c++] = r;
    uint64_t best = N - 1;
    for (uint32_t mask = 0; mask < (1u << c); mask++) {
        uint64_t A = 1;
        for (int i = 0; i < c; i++)
            if (mask & (1u << i)) A *= q[i];
        uint64_t B = N / A;
        uint64_t m;
        if (B == 1) {
            m = A;
        } else {
            uint64_t t = (B - A344770_inv(A, B)) % B;
            m = A * t;
            if (m == 0) m = N;
        }
        if (m >= 1 && m < best) best = m;
    }
    return best;
}

seq_t a(idx_t n)
{
    uint64_t target = A344770_s((uint64_t)n);
    uint64_t cnt = 0;
    for (uint64_t k = 1; k <= (uint64_t)n; k++)
        if (A344770_s(k) == target) cnt++;
    return (seq_t)cnt;
}
