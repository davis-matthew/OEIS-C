/*
 * A359604  a(n) = A359603(n) mod 60.
 * https://oeis.org/A359604
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A359603(n) mod 60, where A359603 is the Dirichlet inverse
 *            of f(n) = 1 + A003415(n)*A276086(n); a(1) = 1, a(n) = -Sum_{d|n,
 *            d<n} f(n/d)*a(d). Computed mod 60 with a divisor sieve
 * Range:     u8 n <= 11550, u16 n <= 11550, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11550 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

static uint64_t A359604_deriv_mod60(uint64_t m) {
    if (m < 2) return 0;
    uint64_t res = 0;
    uint64_t rem = m;
    for (uint64_t p = 2; p * p <= rem; p++) {
        if (rem % p == 0) {
            int e = 0;
            while (rem % p == 0) { rem /= p; e++; }
            res = (res + ((m / p) % 60) * (uint64_t)e) % 60;
        }
    }
    if (rem > 1) res = (res + (m / rem) % 60) % 60;
    return res;
}

static uint64_t A359604_exp_mod60(uint64_t m) {
    static const unsigned pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    uint64_t res = 1;
    uint64_t r = m;
    for (int k = 0; r > 0 && k < 16; k++) {
        uint64_t d = r % pr[k];
        r /= pr[k];
        for (uint64_t j = 0; j < d; j++) res = (res * pr[k]) % 60;
    }
    return res;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    uint32_t *f = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint32_t *acc = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint32_t *r = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    for (size_t m = 1; m <= N; m++) {
        f[m] = (uint32_t)((1 + A359604_deriv_mod60(m) * A359604_exp_mod60(m)) % 60);
    }
    for (size_t d = 1; d <= N; d++) {
        if (d == 1) r[d] = 1;
        else r[d] = (60 - acc[d] % 60) % 60;
        for (size_t m = 2 * d; m <= N; m += d) {
            acc[m] = (uint32_t)((acc[m] + (uint64_t)f[m / d] * r[d]) % 60);
        }
    }
    uint32_t result = r[N];
    free(f);
    free(acc);
    free(r);
    return (seq_t)result;
}
