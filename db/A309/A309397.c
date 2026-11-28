/*
 * A309397  a(n) = gcd(n^2, A001008(n-1)) for n > 1.
 * https://oeis.org/A309397
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n^2, numerator(H(n-1))); for each prime p^e || n,
 *            v_p(numerator H(n-1)) is found from the p-adic sum of 1/i modulo
 *            p^(f+2e), and a(n) = Product p^min(2e, v_p)
 * Range:     u8 n <= 16, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t a309397_inv(uint64_t a, uint64_t m) {
    __int128 r0 = (__int128)m, r1 = (__int128)(a % m), t0 = 0, t1 = 1;
    while (r1 != 0) {
        __int128 q = r0 / r1, tmp;
        tmp = r0 - q * r1; r0 = r1; r1 = tmp;
        tmp = t0 - q * t1; t0 = t1; t1 = tmp;
    }
    if (t0 < 0) t0 += (__int128)m;
    return (uint64_t)t0;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n, m, x, p;
    seq_t res = 1;
    if (n <= 1) return (seq_t)1;
    m = N - 1;
    x = N;
    for (p = 2; p <= x; p++) {
        int e = 0, f = 0, K, k, vh;
        uint64_t M, pf, i, T = 0, pw[70];
        if (p * p > x) p = x;
        if (x % p != 0) continue;
        while (x % p == 0) { x /= p; e++; }
        pf = 1;
        while (pf * p <= m) { pf *= p; f++; }
        K = f + 2 * e;
        M = 1;
        for (k = 0; k < K; k++) M *= p;
        pw[0] = 1;
        for (k = 1; k <= f; k++) pw[k] = pw[k - 1] * p;
        for (i = 1; i <= m; i++) {
            uint64_t u = i;
            int v = 0;
            while (u % p == 0) { u /= p; v++; }
            {
                uint64_t term = pw[f - v] % M;
                term = (uint64_t)(((unsigned __int128)term * a309397_inv(u, M)) % M);
                T = (T + term) % M;
            }
        }
        if (T == 0) vh = 2 * e;
        else {
            int vt = 0;
            while (T % p == 0) { T /= p; vt++; }
            vh = vt - f;
            if (vh < 0) vh = 0;
            if (vh > 2 * e) vh = 2 * e;
        }
        for (k = 0; k < vh; k++) res *= (seq_t)p;
    }
    return res;
}
