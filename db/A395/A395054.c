/*
 * A395054  Numbers k such that the greatest prime dividing A276085(k) is
 *          larger than the greatest prime dividing k, where A276085 is fully
 *          additive with a(p) = p#/p.
 * https://oeis.org/A395054
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k>1 with A006530(A276085(k)) > A006530(k); found by
 *            a scan over k that uses a bignum A276085(k) and trial division
 *            by the primes <= gpf(k) (any remainder > 1 means a larger prime
 *            divides it)
 * Range:     u8 n <= 151, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t *g_terms = NULL;
static size_t g_nterms = 0, g_cap = 0;
static uint64_t g_scanned = 1;

static uint32_t *g_pr = NULL;
static size_t g_npr = 0;
static uint64_t g_prlim = 0;

static void gp_ensure(uint64_t lim) {
    if (g_prlim >= lim) return;
    uint64_t L = g_prlim ? g_prlim : 1024;
    while (L < lim) L *= 2;
    char *s = (char *)calloc((size_t)L + 1, 1);
    free(g_pr);
    g_pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)L / 2 + 16));
    g_npr = 0;
    for (uint64_t i = 2; i <= L; i++) {
        if (!s[i]) {
            g_pr[g_npr++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= L; j += i) s[j] = 1;
        }
    }
    free(s);
    g_prlim = L;
}

static bool gp_check(uint64_t k) {
    uint64_t fr[20], fe[20];
    int fc = 0;
    uint64_t m = k;
    gp_ensure(k + 1);
    for (size_t i = 0; i < g_npr && (uint64_t)g_pr[i] * g_pr[i] <= m; i++) {
        uint64_t q = g_pr[i];
        if (m % q == 0) {
            uint64_t e = 0;
            while (m % q == 0) { m /= q; e++; }
            fr[fc] = q; fe[fc] = e; fc++;
        }
    }
    if (m > 1) { fr[fc] = m; fe[fc] = 1; fc++; }
    uint64_t p = fr[fc - 1];
    if (p == k) return false; /* prime: A276085 is p#/p, all prime factors < p */

    size_t L = (size_t)(2 * p / 32) + 8;
    uint32_t *M = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *P = (uint32_t *)calloc(L, sizeof(uint32_t));
    size_t plen = 1;
    P[0] = 1;
    int fi = 0;
    for (size_t i = 0; i < g_npr && g_pr[i] <= p; i++) {
        uint64_t q = g_pr[i];
        if (fi < fc && fr[fi] == q) {
            uint64_t e = fe[fi++];
            uint64_t carry = 0;
            size_t j;
            for (j = 0; j < plen; j++) {
                uint64_t t = (uint64_t)M[j] + (uint64_t)P[j] * e + carry;
                M[j] = (uint32_t)t;
                carry = t >> 32;
            }
            for (; carry && j < L; j++) {
                uint64_t t = (uint64_t)M[j] + carry;
                M[j] = (uint32_t)t;
                carry = t >> 32;
            }
        }
        uint64_t carry = 0;
        for (size_t j = 0; j < plen; j++) {
            uint64_t t = (uint64_t)P[j] * q + carry;
            P[j] = (uint32_t)t;
            carry = t >> 32;
        }
        if (carry) P[plen++] = (uint32_t)carry;
    }
    size_t len = L;
    while (len > 0 && M[len - 1] == 0) len--;
    bool smooth = false;
    for (size_t i = 0; i < g_npr && g_pr[i] <= p; i++) {
        uint64_t q = g_pr[i];
        if (len == 1 && M[0] == 1) break;
        for (;;) {
            uint64_t r = 0;
            for (size_t j = len; j-- > 0;)
                r = ((r << 32) | M[j]) % q;
            if (r != 0) break;
            uint64_t rr = 0;
            for (size_t j = len; j-- > 0;) {
                uint64_t cur = (rr << 32) | M[j];
                M[j] = (uint32_t)(cur / q);
                rr = cur % q;
            }
            while (len > 0 && M[len - 1] == 0) len--;
            if (len == 1 && M[0] == 1) break;
        }
    }
    smooth = (len == 1 && M[0] == 1);
    free(M);
    free(P);
    return !smooth;
}

seq_t a(idx_t n) {
    while (g_nterms < (size_t)n) {
        g_scanned++;
        if (gp_check(g_scanned)) {
            if (g_nterms == g_cap) {
                g_cap = g_cap ? g_cap * 2 : 1024;
                g_terms = (uint64_t *)realloc(g_terms, g_cap * sizeof(uint64_t));
            }
            g_terms[g_nterms++] = g_scanned;
        }
    }
    return (seq_t)g_terms[n - 1];
}
