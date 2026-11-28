/*
 * A141229  Odd numbers k for which A006694((k-1)/2) = 3.
 * https://oeis.org/A141229
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over odd k, keeping k when A006694((k-1)/2) = 3, where
 *            A006694((k-1)/2) = Sum_{d|k, d>1} phi(d)/ord_d(2); only k with
 *            at most 4 divisors can qualify (each divisor d>1 contributes at
 *            least 1)
 * Range:     u8 n <= 6, u16 n <= 454, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A141229_pw2(uint64_t e, uint64_t m) {
    uint64_t r = 1 % m, b = 2 % m;
    while (e) {
        if (e & 1) r = (r * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return r;
}

static uint64_t A141229_phi(uint64_t d, const uint32_t *spf) {
    uint64_t r = d;
    while (d > 1) {
        uint64_t p = spf[d];
        r = r / p * (p - 1);
        while (d % p == 0) d /= p;
    }
    return r;
}

/* index = phi(d)/ord_d(2) */
static uint64_t A141229_index(uint64_t d, const uint32_t *spf) {
    uint64_t phi = A141229_phi(d, spf);
    uint64_t ord = phi, t = phi;
    while (t > 1) {
        uint64_t q = spf[t];
        while (t % q == 0) t /= q;
        while (ord % q == 0 && A141229_pw2(ord / q, d) == 1) ord /= q;
    }
    return phi / ord;
}

static uint64_t *A141229_terms = NULL;
static size_t A141229_cnt = 0;
static size_t A141229_cap = 0;
static uint64_t A141229_limit = 0;

static void A141229_push(uint64_t v) {
    if (A141229_cnt == A141229_cap) {
        size_t nc = A141229_cap ? A141229_cap * 2 : 1024;
        uint64_t *np = (uint64_t *)realloc(A141229_terms, nc * sizeof(uint64_t));
        if (!np) return;
        A141229_terms = np;
        A141229_cap = nc;
    }
    A141229_terms[A141229_cnt++] = v;
}

static void A141229_extend(void) {
    uint64_t lim = A141229_limit ? A141229_limit * 2 : ((uint64_t)1 << 16);
    uint32_t *spf = (uint32_t *)calloc((size_t)lim + 1, sizeof(uint32_t));
    if (!spf) return;
    for (uint64_t i = 2; i <= lim; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= lim; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    A141229_cnt = 0;
    for (uint64_t k = 3; k <= lim; k += 2) {
        uint64_t ps[16]; int es[16]; int c = 0;
        uint64_t t = k, tau = 1;
        while (t > 1) {
            uint64_t p = spf[t]; int e = 0;
            while (t % p == 0) { t /= p; e++; }
            ps[c] = p; es[c] = e; c++;
            tau *= (uint64_t)(e + 1);
            if (tau > 4) break;
        }
        if (tau > 4) continue;
        uint64_t divs[8]; int nd = 1; divs[0] = 1;
        for (int i = 0; i < c; i++) {
            int cur = nd;
            uint64_t pp = 1;
            for (int e = 1; e <= es[i]; e++) {
                pp *= ps[i];
                for (int j = 0; j < cur; j++) divs[nd++] = divs[j] * pp;
            }
        }
        uint64_t sum = 0;
        for (int j = 1; j < nd && sum <= 3; j++) sum += A141229_index(divs[j], spf);
        if (sum == 3) A141229_push(k);
    }
    free(spf);
    A141229_limit = lim;
}

seq_t a(idx_t n) {
    while (A141229_cnt < (size_t)n) A141229_extend();
    return (seq_t)A141229_terms[(size_t)(n - 1)];
}
