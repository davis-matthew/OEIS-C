/*
 * A129828  Odd primes p such that p divides both Apery numbers
 *          A005259((p-3)/2) and A005259((p+1)/2).
 * https://oeis.org/A129828
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   search over odd primes p; p is a term iff p | A005259((p-3)/2).
 *            Mod p, with m = (p-3)/2, A005259(m) = Sum_{k=0..m} t(k)^2, where
 *            t(k+1) = t(k)*(m-k)*(m+k+1)/(k+1)^2. The sum is tracked as a
 *            fraction M/((k!)^4), so no inverses are needed: N(k+1) =
 *            N(k)*(m-k)*(m+k+1), M(k+1) = M(k)*(k+1)^4 + N(k+1)...
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 7, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A129828_B 8

static uint64_t *A129828_found = 0;
static size_t A129828_cnt = 0, A129828_cap = 0;
static uint64_t A129828_next = 3;

static bool A129828_isprime(uint64_t p) {
    if (p < 2) return false;
    if (p % 2 == 0) return p == 2;
    for (uint64_t d = 3; d * d <= p; d += 2)
        if (p % d == 0) return false;
    return true;
}

/* x < 2^50: reduce mod p using a floating-point quotient estimate */
static inline uint64_t A129828_red(uint64_t x, uint64_t p, double pinv) {
    uint64_t q = (uint64_t)((double)x * pinv);
    int64_t r = (int64_t)(x - q * p);
    int64_t ip = (int64_t)p;
    if (r < 0) r += ip;
    if (r < 0) r += ip;
    if (r >= ip) r -= ip;
    if (r >= ip) r -= ip;
    return (uint64_t)r;
}

static void A129828_batch(const uint64_t *P) {
    uint64_t m[A129828_B], N[A129828_B], M[A129828_B], f[A129828_B];
    uint64_t d[A129828_B], g[A129828_B], e[A129828_B], res[A129828_B];
    double pi[A129828_B];
    uint64_t mmax = 0;
    int j;
    for (j = 0; j < A129828_B; j++) {
        uint64_t p = P[j];
        m[j] = (p - 3) / 2;
        if (m[j] > mmax) mmax = m[j];
        N[j] = 1; M[j] = 1; res[j] = 1;
        f[j] = ((m[j] % p) * ((m[j] + 1) % p)) % p;   /* (m-0)(m+0+1) */
        d[j] = 2 % p;                                  /* 2(k+1) */
        g[j] = 1 % p;                                  /* (k+1)^2 */
        e[j] = 3 % p;                                  /* 2k+3 */
        pi[j] = 1.0 / (double)p;
    }
    for (uint64_t k = 0; k < mmax; k++) {
        for (j = 0; j < A129828_B; j++) {
            uint64_t p = P[j];
            double pv = pi[j];
            uint64_t nn = A129828_red(N[j] * f[j], p, pv);
            uint64_t g4 = A129828_red(g[j] * g[j], p, pv);
            uint64_t mm = A129828_red(M[j] * g4 + nn * nn, p, pv);
            N[j] = nn;
            M[j] = mm;
            res[j] = (k + 1 == m[j]) ? mm : res[j];
            uint64_t ff = f[j], dd = d[j];
            f[j] = (ff >= dd) ? ff - dd : ff + p - dd;
            dd += 2; if (dd >= p) dd -= p; d[j] = dd;
            uint64_t gg = g[j] + e[j]; if (gg >= p) gg -= p; g[j] = gg;
            uint64_t ee = e[j] + 2; if (ee >= p) ee -= p; e[j] = ee;
        }
    }
    for (j = 0; j < A129828_B; j++) {
        if (m[j] > 0 && res[j] == 0) {
            if (A129828_cnt == A129828_cap) {
                A129828_cap = A129828_cap ? A129828_cap * 2 : 16;
                A129828_found = (uint64_t *)realloc(A129828_found,
                                    A129828_cap * sizeof(uint64_t));
            }
            A129828_found[A129828_cnt++] = P[j];
        }
    }
}

seq_t a(idx_t n) {
    while (A129828_cnt < (size_t)n) {
        uint64_t P[A129828_B];
        int b = 0;
        while (b < A129828_B) {
            uint64_t c = A129828_next;
            A129828_next += 2;
            if (A129828_isprime(c)) P[b++] = c;
        }
        A129828_batch(P);
    }
    return (seq_t)A129828_found[n - 1];
}
