/*
 * A139208  Numbers 2*k+1 for which numbers A006694(k) are record values for
 *          A006694.
 * https://oeis.org/A139208
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- sieve A006694(k) = (Sum_{d | 2k+1} phi(d)/ord_d(2)) -
 *            1 for all odd m = 2k+1 up to a growing limit, and list the m at
 *            which a new record value occurs
 * Range:     u8 n <= 14, u16 n <= 37, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A139208_recs = NULL;
static size_t A139208_nrecs = 0;
static uint64_t A139208_limit = 0;

static uint32_t A139208_pw(uint32_t b, uint32_t e, uint32_t m) {
    uint64_t r = 1 % m, x = b % m;
    while (e) {
        if (e & 1) r = r * x % m;
        x = x * x % m;
        e >>= 1;
    }
    return (uint32_t)r;
}

static uint32_t A139208_gcd(uint32_t a, uint32_t b) {
    while (b) { uint32_t t = a % b; a = b; b = t; }
    return a;
}

static void A139208_compute(uint64_t L) {
    size_t H = (size_t)(L / 2 + 1);
    uint32_t *spf = (uint32_t *)calloc(H, sizeof(uint32_t));
    uint32_t *ord = (uint32_t *)calloc(H, sizeof(uint32_t));
    uint32_t *cnt = (uint32_t *)calloc(H, sizeof(uint32_t));
    for (uint64_t p = 3; p <= L; p += 2) {
        if (spf[p >> 1] == 0) {
            spf[p >> 1] = (uint32_t)p;
            for (uint64_t j = p * p; j <= L; j += 2 * p)
                if (spf[j >> 1] == 0) spf[j >> 1] = (uint32_t)p;
        }
    }
    ord[0] = 1;
    for (uint64_t d = 3; d <= L; d += 2) {
        uint32_t p = spf[d >> 1];
        uint64_t r = d, pe = 1;
        while (r % p == 0) { r /= p; pe *= p; }
        if (r == 1) {
            if (pe == p) {
                uint32_t t = p - 1, u = t;
                while ((u & 1) == 0) u >>= 1;
                uint32_t rest = u;
                while (rest > 1) {
                    uint32_t q = spf[rest >> 1];
                    while (rest % q == 0) rest /= q;
                    while (t % q == 0 && A139208_pw(2, t / q, p) == 1) t /= q;
                }
                while ((t & 1) == 0 && A139208_pw(2, t / 2, p) == 1) t /= 2;
                ord[d >> 1] = t;
            } else {
                uint32_t o = ord[(pe / p) >> 1];
                if (A139208_pw(2, o, (uint32_t)pe) == 1) ord[d >> 1] = o;
                else ord[d >> 1] = o * p;
            }
        } else {
            uint32_t x = ord[pe >> 1], y = ord[r >> 1];
            ord[d >> 1] = (uint32_t)((uint64_t)x / A139208_gcd(x, y) * y);
        }
    }
    for (uint64_t d = 1; d <= L; d += 2) {
        uint64_t phi = d, x = d;
        while (x > 1) {
            uint32_t p = spf[x >> 1];
            while (x % p == 0) x /= p;
            phi = phi / p * (p - 1);
        }
        uint32_t f = (uint32_t)(phi / ord[d >> 1]);
        for (uint64_t m = d; m <= L; m += 2 * d) cnt[m >> 1] += f;
    }
    free(A139208_recs);
    A139208_recs = (uint32_t *)malloc(64 * sizeof(uint32_t));
    size_t cap = 64;
    A139208_nrecs = 0;
    int64_t best = -1;
    for (uint64_t m = 1; m <= L; m += 2) {
        int64_t v = (int64_t)cnt[m >> 1] - 1;
        if (v > best) {
            best = v;
            if (A139208_nrecs == cap) {
                cap *= 2;
                A139208_recs = (uint32_t *)realloc(A139208_recs, cap * sizeof(uint32_t));
            }
            A139208_recs[A139208_nrecs++] = (uint32_t)m;
        }
    }
    A139208_limit = L;
    free(spf); free(ord); free(cnt);
}

seq_t a(idx_t n) {
    if (A139208_limit == 0) A139208_compute((uint64_t)1 << 14);
    while (A139208_nrecs < (size_t)n) A139208_compute(A139208_limit * 4);
    return (seq_t)A139208_recs[(size_t)(n - 1)];
}
