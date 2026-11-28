/*
 * A270266  Numbers that are values of the reduced totient function (A002174)
 *          but not of the totient function (A002202).
 * https://oeis.org/A270266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number that is a value of the reduced totient
 *            function (A002174) but not of the totient function (A002202);
 *            computed by a sieve over a doubling limit L
 * Range:     u8 n <= 5, u16 n <= 4424, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A270266_terms = NULL;
static idx_t A270266_cnt = 0;
static uint64_t A270266_limit = 0;

static uint64_t A270266_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t A270266_contrib(uint64_t v, uint64_t d, const uint32_t *spf, uint64_t L) {
    uint64_t p = d + 1;
    if (p > L + 1 || p < 2 || spf[p] != p) return 1;
    if (p == 2) {
        uint64_t c = 1, w = v;
        while (w % 2 == 0) { c *= 2; w /= 2; }
        return c;
    }
    uint64_t c = d;
    while ((v / c) % p == 0) c *= p;
    return c;
}

static void A270266_build(uint64_t L) {
    uint64_t M = 8 * L;
    uint32_t *spf = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    uint32_t *phi = (uint32_t *)malloc((M + 1) * sizeof(uint32_t));
    unsigned char *tot = (unsigned char *)calloc(L + 1, 1);
    uint64_t i, j, v;
    idx_t cap = 0;
    for (i = 2; i <= L + 1; i++)
        if (spf[i] == 0)
            for (j = i; j <= L + 1; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
    for (i = 0; i <= M; i++) phi[i] = (uint32_t)i;
    for (i = 2; i <= M; i++)
        if (phi[i] == i)
            for (j = i; j <= M; j += i) phi[j] -= phi[j] / (uint32_t)i;
    for (i = 1; i <= M; i++)
        if (phi[i] <= L) tot[phi[i]] = 1;
    free(phi);
    free(A270266_terms);
    A270266_terms = NULL;
    A270266_cnt = 0;
    for (v = 2; v <= L; v += 2) {
        if (tot[v]) continue;
        uint64_t divs[8192];
        int nd = 1;
        uint64_t w = v;
        divs[0] = 1;
        while (w > 1) {
            uint64_t p = spf[w];
            int e = 0;
            while (w % p == 0) { w /= p; e++; }
            int cur = nd;
            uint64_t pw = 1;
            for (int k = 1; k <= e; k++) {
                pw *= p;
                for (int t = 0; t < cur; t++) divs[nd++] = divs[t] * pw;
            }
        }
        uint64_t lc = 1;
        bool ok = false;
        for (int t = 0; t < nd; t++) {
            uint64_t c = A270266_contrib(v, divs[t], spf, L);
            if (c > 1) lc = lc / A270266_gcd(lc, c) * c;
            if (lc == v) { ok = true; break; }
        }
        if (ok) {
            if (A270266_cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                A270266_terms = (uint64_t *)realloc(A270266_terms, sizeof(uint64_t) * cap);
            }
            A270266_terms[A270266_cnt++] = v;
        }
    }
    free(spf);
    free(tot);
    A270266_limit = L;
}

seq_t a(idx_t n) {
    if (A270266_limit == 0) A270266_build(1 << 14);
    while (A270266_cnt < n) A270266_build(A270266_limit * 2);
    return (seq_t)A270266_terms[n - 1];
}
