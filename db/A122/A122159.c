/*
 * A122159  Period of A002067 modulo prime(n).
 * https://oeis.org/A122159
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least period of A002067 mod prime(n), where A002067(m) =
 *            Sum_{k=0..m-1} binomial(2*m,2*k)*A002067(k)*A002067(m-k-1),
 *            A002067(0) = 1. The code computes the terms mod p by this
 *            recurrence, using Lucas' theorem for the binomials. It then
 *            finds the least divisor d of 2(p-1) that is a period of...
 * Range:     u8 n <= 32, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/nth_prime.h"

static uint64_t pm_pow(uint64_t b, uint64_t e, uint64_t p) {
    uint64_t r = 1 % p;
    b %= p;
    while (e) {
        if (e & 1) r = r * b % p;
        b = b * b % p;
        e >>= 1;
    }
    return r;
}

static uint64_t pm_binom(uint64_t n, uint64_t k, uint64_t p,
                         const uint64_t *f, const uint64_t *fi) {
    uint64_t r = 1;
    while (n || k) {
        uint64_t ni = n % p, ki = k % p;
        if (ki > ni) return 0;
        r = r * f[ni] % p * fi[ki] % p * fi[ni - ki] % p;
        n /= p;
        k /= p;
    }
    return r;
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    uint64_t p = nth_prime(n);
    uint64_t L = 2 * (p - 1);
    uint64_t i, m, k;
    uint64_t *f = (uint64_t *)malloc(p * sizeof(uint64_t));
    uint64_t *fi = (uint64_t *)malloc(p * sizeof(uint64_t));
    uint64_t *t = (uint64_t *)malloc(L * sizeof(uint64_t));
    if (!f || !fi || !t) {
        free(f); free(fi); free(t);
        return (seq_t)0;
    }
    f[0] = 1;
    for (i = 1; i < p; i++) f[i] = f[i - 1] * i % p;
    fi[p - 1] = pm_pow(f[p - 1], p - 2, p);
    for (i = p - 1; i >= 1; i--) fi[i - 1] = fi[i] * i % p;

    t[0] = 1 % p;
    for (m = 1; m < L; m++) {
        uint64_t s = 0;
        for (k = 0; k < m; k++) {
            if (t[k] == 0 || t[m - 1 - k] == 0) continue;
            uint64_t c = pm_binom(2 * m, 2 * k, p, f, fi);
            s = (s + c * t[k] % p * t[m - 1 - k]) % p;
        }
        t[m] = s;
    }

    uint64_t ans = L;
    for (uint64_t d = 1; d <= L; d++) {
        if (L % d) continue;
        int ok = 1;
        for (i = 0; i + d < L; i++) {
            if (t[i] != t[i + d]) { ok = 0; break; }
        }
        if (ok) { ans = d; break; }
    }
    free(f); free(fi); free(t);
    return (seq_t)ans;
}
