/*
 * A113524  Semiprimes in A056106.
 * https://oeis.org/A113524
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   sieve k >= 0 over the roots of 3k^2 - k + 1 == 0 (mod p); a(n) =
 *            n-th value of A056106(k) = 3k^2 - k + 1 that has bigomega = 2
 * Range:     u8 n <= 4, u16 n <= 56, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t A113524_powmod(uint64_t b, uint64_t e, uint64_t p) {
    uint64_t r = 1 % p;
    b %= p;
    while (e) {
        if (e & 1) r = r * b % p;
        b = b * b % p;
        e >>= 1;
    }
    return r;
}

/* SHARED_HELPER: modular square root mod odd prime p (Tonelli-Shanks), p < 2^32 */
static uint64_t A113524_sqrtmod(uint64_t a, uint64_t p) {
    a %= p;
    if (a == 0) return 0;
    uint64_t q = p - 1, s = 0;
    while ((q & 1) == 0) { q >>= 1; s++; }
    if (s == 1) return A113524_powmod(a, (p + 1) / 4, p);
    uint64_t z = 2;
    while (A113524_powmod(z, (p - 1) / 2, p) != p - 1) z++;
    uint64_t m = s;
    uint64_t c = A113524_powmod(z, q, p);
    uint64_t t = A113524_powmod(a, q, p);
    uint64_t r = A113524_powmod(a, (q + 1) / 2, p);
    while (t != 1) {
        uint64_t i = 0, tt = t;
        while (tt != 1) { tt = tt * tt % p; i++; }
        uint64_t b = c;
        for (uint64_t j = 0; j + 1 < m - i; j++) b = b * b % p;
        m = i;
        c = b * b % p;
        t = t * c % p;
        r = r * b % p;
    }
    return r;
}

static uint64_t *A113524_ks = 0;
static size_t A113524_cnt = 0;

static void A113524_strike(uint64_t *rem, unsigned char *cnt, uint64_t K,
                           uint64_t r, uint64_t p) {
    for (uint64_t k = r; k < K; k += p) {
        while (rem[k] % p == 0) {
            rem[k] /= p;
            if (cnt[k] < 3) cnt[k]++;
        }
    }
}

static void A113524_build(uint64_t K) {
    uint64_t *rem = (uint64_t *)malloc(K * sizeof(uint64_t));
    unsigned char *cnt = (unsigned char *)calloc(K, 1);
    for (uint64_t k = 0; k < K; k++) rem[k] = 3 * k * k - k + 1;

    uint64_t fmax = 3 * (K - 1) * (K - 1) - (K - 1) + 1;
    uint64_t P = 1;
    while (P * P <= fmax) P++;
    unsigned char *comp = (unsigned char *)calloc(P + 1, 1);
    for (uint64_t p = 2; p <= P; p++) {
        if (comp[p]) continue;
        for (uint64_t j = p * p; j <= P; j += p) comp[j] = 1;
        if (p == 2) continue;              /* f(k) is always odd */
        if (p == 3) { A113524_strike(rem, cnt, K, 1, 3); continue; }
        uint64_t d = (p - 11 % p) % p;     /* discriminant -11 */
        if (d != 0 && A113524_powmod(d, (p - 1) / 2, p) != 1) continue;
        uint64_t s = A113524_sqrtmod(d, p);
        uint64_t inv6 = A113524_powmod(6, p - 2, p);
        uint64_t r1 = (1 + s) % p * inv6 % p;
        uint64_t r2 = (1 + p - s) % p * inv6 % p;
        A113524_strike(rem, cnt, K, r1, p);
        if (r2 != r1) A113524_strike(rem, cnt, K, r2, p);
    }
    free(comp);

    free(A113524_ks);
    A113524_ks = (uint64_t *)malloc(K * sizeof(uint64_t));
    A113524_cnt = 0;
    for (uint64_t k = 0; k < K; k++) {
        unsigned c = cnt[k] + (rem[k] > 1 ? 1u : 0u);
        if (c == 2) A113524_ks[A113524_cnt++] = k;
    }
    free(rem);
    free(cnt);
}

seq_t a(idx_t n) {
    static uint64_t K = 0;
    while (A113524_cnt < (size_t)n) {
        K = K ? K * 2 : 4096;
        A113524_build(K);
    }
    seq_t kk = (seq_t)A113524_ks[(size_t)(n - 1)];
    return 3 * kk * kk - kk + 1;
}
