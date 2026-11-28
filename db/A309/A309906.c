/*
 * A309906  a(n) is the smallest number of divisors of p^n - 1 that may
 *          possibly occur for arbitrarily large primes p.
 * https://oeis.org/A309906
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000005(A079612(n))*2^A000005(n), where
 *            A000005(A079612(n)) = (v2(n)+3) * Prod_{odd prime p, (p-1)|n}
 *            (v_p(n)+2) for even n, and 2 for odd n
 * Range:     u8 n <= 5, u16 n <= 35, u32 n <= 239, u64 n <= 2519,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a309906_is_prime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t a309906_tau(uint64_t m)
{
    uint64_t r = 1;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            r *= (e + 1);
        }
    }
    if (m > 1) r *= 2;
    return r;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t t2;  /* tau(A079612(n)) */

    if (N & 1ULL) {
        t2 = 2;
    } else {
        uint64_t tmp = N, t = 0;
        while ((tmp & 1ULL) == 0) { t++; tmp >>= 1; }
        t2 = t + 3;
        for (uint64_t d = 2; d <= N; d += 2) {
            if (N % d != 0) continue;
            uint64_t p = d + 1;
            if (!a309906_is_prime(p)) continue;
            uint64_t vp = 0, x = N;
            while (x % p == 0) { vp++; x /= p; }
            t2 *= (vp + 2);
        }
    }

    seq_t result = (seq_t)t2;
    uint64_t k = a309906_tau(N);
    for (uint64_t i = 0; i < k; i++)
        result *= 2;
    return result;
}
