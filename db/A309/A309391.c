/*
 * A309391  a(n) = gcd(n, A064169(n-2)) for n > 2.
 * https://oeis.org/A309391
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n, numerator(H_{n-1})), H_m = Sum_{i=1..m} 1/i;
 *            computed prime by prime from p-adic valuations of H_{n-1}
 *            (sieve-free, O(n) per prime power of n)
 * Range:     u8 n <= 256, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9998 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 a309391_u128;

static a309391_u128 a309391_inv(a309391_u128 a, a309391_u128 m)
{
    __int128 r0 = (__int128)m, r1 = (__int128)(a % m);
    __int128 t0 = 0, t1 = 1;
    while (r1 != 0) {
        __int128 q = r0 / r1, t;
        t = r0 - q * r1; r0 = r1; r1 = t;
        t = t0 - q * t1; t0 = t1; t1 = t;
    }
    if (t0 < 0) t0 += (__int128)m;
    return (a309391_u128)t0;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, rem = N, p;
    seq_t result = 1;
    if (N < 3) return (seq_t)1;

    for (p = 2; p <= rem; p = (p == 2 ? 3 : p + 2)) {
        int e = 0;
        uint64_t pe = 1, pq, i;
        int q = 0, w;
        a309391_u128 M, S = 0;
        if (p * p > rem && rem > 1) p = rem;   /* remaining cofactor is prime */
        if (rem % p != 0) continue;
        while (rem % p == 0) { rem /= p; e++; pe *= p; }

        /* q = largest with p^q <= n-1 */
        pq = 1;
        while (pq <= (N - 1) / p) { pq *= p; q++; }
        M = (a309391_u128)pq * (a309391_u128)pe;

        for (i = 1; i <= N - 1; i++) {
            uint64_t x = i;
            int v = 0;
            a309391_u128 term, pw = 1;
            int k;
            while (x % p == 0) { x /= p; v++; }
            for (k = 0; k < q - v; k++) pw *= p;
            term = (pw % M) * a309391_inv((a309391_u128)x, M) % M;
            S = (S + term) % M;
        }

        if (S == 0) w = q + e;
        else {
            w = 0;
            while (S % p == 0) { S /= p; w++; }
        }
        w -= q;
        if (w < 0) w = 0;
        if (w > e) w = e;
        while (w-- > 0) result *= (seq_t)p;
    }
    return result;
}
