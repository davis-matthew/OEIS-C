/*
 * A354936  Row 6 of A354940: Numbers k for which A345992(k) = 6, divided by
 *          6.
 * https://oeis.org/A354936
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m where k = 6*m is the n-th number with A345992(k) = 6,
 *            found by search over m = 1, 2, 3,
 * Range:     u8 n <= 29, u16 n <= 3322, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

static uint64_t A354936_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static int64_t A354936_inv(int64_t a, int64_t mod) {
    int64_t b = mod, x0 = 1, x1 = 0;
    a %= mod;
    while (b != 0) {
        int64_t q = a / b, t = a % b;
        a = b; b = t;
        t = x0 - q * x1; x0 = x1; x1 = t;
    }
    x0 %= mod;
    if (x0 < 0) x0 += mod;
    return x0;
}

/* A345992(k) for k >= 2 */
static uint64_t A354936_A345992(uint64_t k) {
    uint64_t pe[20];
    size_t c = 0;
    uint64_t n = k;
    for (uint64_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            uint64_t q = 1;
            while (n % p == 0) { n /= p; q *= p; }
            pe[c++] = q;
        }
    }
    if (n > 1) pe[c++] = n;
    uint64_t best = k;
    size_t total = (size_t)1 << c;
    for (size_t mask = 0; mask < total; ++mask) {
        uint64_t r = 0, M = 1;
        for (size_t i = 0; i < c; ++i) {
            uint64_t q = pe[i];
            uint64_t t = (mask & ((size_t)1 << i)) ? q - 1 : 0;
            uint64_t inv = (uint64_t)A354936_inv((int64_t)(M % q), (int64_t)q);
            uint64_t diff = (t + q - (r % q)) % q;
            uint64_t kk = (diff * inv) % q;
            r += M * kk;
            M *= q;
        }
        uint64_t cand = (r == 0) ? k : r;
        if (cand < best) best = cand;
    }
    return A354936_gcd(k, best);
}

static uint64_t *A354936_found = NULL;
static size_t A354936_cnt = 0, A354936_cap = 0;
static uint64_t A354936_next = 1;

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (A354936_cnt < (size_t)n) {
        uint64_t m = A354936_next++;
        if (A354936_A345992(6 * m) == 6) {
            if (A354936_cnt == A354936_cap) {
                A354936_cap = A354936_cap ? A354936_cap * 2 : 1024;
                A354936_found = (uint64_t *)realloc(A354936_found, A354936_cap * sizeof(uint64_t));
            }
            A354936_found[A354936_cnt++] = m;
        }
    }
    return (seq_t)A354936_found[n - 1];
}
