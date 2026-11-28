/*
 * A289277  a(n) = A005259(n) mod 2*n+1.
 * https://oeis.org/A289277
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005259(n) mod (2n+1), with A005259(n) = Sum_{k=0..n}
 *            (C(n,k)*C(n+k,k))^2. Terms t_k = C(n,k)C(n+k,k) are tracked mod
 *            m=2n+1 via t_{k+1} = t_k*(n-k)(n+k+1)/(k+1)^2, keeping primes
 *            dividing m as separate exponents so the division stays exact
 * Range:     u8 n <= 127, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A289277_u128;

static uint64_t A289277_mm(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((A289277_u128)a * b) % m);
}

static uint64_t A289277_inv(uint64_t a, uint64_t m) {
    __int128 r0 = (__int128)m, r1 = (__int128)(a % m);
    __int128 s0 = 0, s1 = 1;
    while (r1 != 0) {
        __int128 q = r0 / r1;
        __int128 t = r0 - q * r1; r0 = r1; r1 = t;
        t = s0 - q * s1; s0 = s1; s1 = t;
    }
    s0 %= (__int128)m;
    if (s0 < 0) s0 += (__int128)m;
    return (uint64_t)s0;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t m = 2 * (uint64_t)n + 1;
    uint64_t ps[40];
    int e[40];
    int np = 0;
    uint64_t r = m;
    for (uint64_t p = 2; p * p <= r; p++) {
        if (r % p == 0) {
            ps[np] = p; e[np] = 0; np++;
            while (r % p == 0) r /= p;
        }
    }
    if (r > 1) { ps[np] = r; e[np] = 0; np++; }

    uint64_t u = 1 % m;
    uint64_t result = 1 % m;
    for (uint64_t k = 0; k < (uint64_t)n; k++) {
        uint64_t nums[2] = { (uint64_t)n - k, (uint64_t)n + k + 1 };
        uint64_t den = k + 1;
        for (int j = 0; j < 2; j++) {
            uint64_t x = nums[j];
            for (int i = 0; i < np; i++)
                while (x % ps[i] == 0) { x /= ps[i]; e[i]++; }
            u = A289277_mm(u, x % m, m);
        }
        for (int j = 0; j < 2; j++) {
            uint64_t x = den;
            for (int i = 0; i < np; i++)
                while (x % ps[i] == 0) { x /= ps[i]; e[i]--; }
            u = A289277_mm(u, A289277_inv(x % m, m), m);
        }
        uint64_t t = u;
        for (int i = 0; i < np && t != 0; i++)
            for (int c = 0; c < e[i]; c++) t = A289277_mm(t, ps[i] % m, m);
        result = (result + A289277_mm(t, t, m)) % m;
    }
    return (seq_t)result;
}
