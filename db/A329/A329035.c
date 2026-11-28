/*
 * A329035  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A329034(i) = A329034(j) for all i, j, where A329034 is the
 *          Möbius transform of A122111.
 * https://oeis.org/A329035
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A329034, where
 *            A329034(n) = Sum_{d|n} mu(n/d)*A122111(d). Computed by a sieve
 *            up to n: A329034 values are compared through residues modulo two
 *            large moduli (the exact values grow to thousands of digits),
 *            then each index gets the rank of the first occ...
 * Range:     u8 n <= 398, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>

static const uint64_t A329035_M1 = 2305843009213693951ULL; /* 2^61-1 */
static const uint64_t A329035_M2 = 1000000000000000003ULL;

static uint64_t A329035_mulmod(uint64_t x, uint64_t y, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)x * y) % m);
}

static uint64_t A329035_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A329035_mulmod(r, b, m);
        b = A329035_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static const uint64_t *A329035_g1 = NULL;
static const uint64_t *A329035_g2 = NULL;

static int A329035_cmp(const void *x, const void *y)
{
    idx_t i = *(const idx_t *)x;
    idx_t j = *(const idx_t *)y;
    if (A329035_g1[i] != A329035_g1[j]) return A329035_g1[i] < A329035_g1[j] ? -1 : 1;
    if (A329035_g2[i] != A329035_g2[j]) return A329035_g2[i] < A329035_g2[j] ? -1 : 1;
    return (i > j) - (i < j);
}

static uint32_t *A329035_build(idx_t N)
{
    size_t sz = (size_t)N + 1;
    uint32_t *spf = (uint32_t *)calloc(sz, sizeof(uint32_t));
    uint32_t *pi = (uint32_t *)calloc(sz, sizeof(uint32_t));
    uint64_t *primes = (uint64_t *)malloc(sz * sizeof(uint64_t));
    int *mu = (int *)calloc(sz, sizeof(int));
    uint64_t *h1 = (uint64_t *)calloc(sz, sizeof(uint64_t));
    uint64_t *h2 = (uint64_t *)calloc(sz, sizeof(uint64_t));
    uint64_t *g1 = (uint64_t *)calloc(sz, sizeof(uint64_t));
    uint64_t *g2 = (uint64_t *)calloc(sz, sizeof(uint64_t));
    idx_t *ord = (idx_t *)malloc(sz * sizeof(idx_t));
    idx_t *first = (idx_t *)calloc(sz, sizeof(idx_t));
    uint32_t *rk = (uint32_t *)calloc(sz, sizeof(uint32_t));
    if (!spf || !pi || !primes || !mu || !h1 || !h2 || !g1 || !g2 ||
        !ord || !first || !rk) abort();

    size_t np = 0;
    for (idx_t i = 2; i <= N; ++i) {
        if (spf[i] == 0) {
            spf[i] = (uint32_t)i;
            primes[np++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
        pi[i] = (uint32_t)np;
    }

    mu[1] = 1;
    for (idx_t i = 2; i <= N; ++i) {
        idx_t p = spf[i], j = i / p;
        mu[i] = (j % p == 0) ? 0 : -mu[j];
    }

    /* A122111 modulo M1, M2 */
    for (idx_t k = 1; k <= N; ++k) {
        uint64_t idxs[64], fr[64];
        int cnt = 0;
        uint64_t total = 0;
        idx_t t = k;
        while (t > 1) {
            idx_t p = spf[t];
            uint64_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            idxs[cnt] = pi[p];
            fr[cnt] = e;
            ++cnt;
            total += e;
        }
        uint64_t r1 = 1, r2 = 1;
        uint64_t remaining = total, last = 1;
        for (int c = 0; c < cnt; ++c) {
            uint64_t len = idxs[c] - last + 1;
            uint64_t q = primes[remaining - 1];
            r1 = A329035_mulmod(r1, A329035_powmod(q, len, A329035_M1), A329035_M1);
            r2 = A329035_mulmod(r2, A329035_powmod(q, len, A329035_M2), A329035_M2);
            remaining -= fr[c];
            last = idxs[c] + 1;
        }
        h1[k] = r1;
        h2[k] = r2;
    }

    /* Moebius transform */
    for (idx_t d = 1; d <= N; ++d) {
        for (idx_t m = 1; d * m <= N; ++m) {
            int s = mu[m];
            if (s == 0) continue;
            idx_t t = d * m;
            if (s > 0) {
                g1[t] = (g1[t] + h1[d]) % A329035_M1;
                g2[t] = (g2[t] + h2[d]) % A329035_M2;
            } else {
                g1[t] = (g1[t] + A329035_M1 - h1[d]) % A329035_M1;
                g2[t] = (g2[t] + A329035_M2 - h2[d]) % A329035_M2;
            }
        }
    }

    for (idx_t k = 0; k < N; ++k) ord[k] = k + 1;
    A329035_g1 = g1;
    A329035_g2 = g2;
    qsort(ord, (size_t)N, sizeof(idx_t), A329035_cmp);

    idx_t grp = ord[0];
    first[ord[0]] = grp;
    for (idx_t t = 1; t < N; ++t) {
        idx_t p = ord[t - 1], c = ord[t];
        if (g1[p] != g1[c] || g2[p] != g2[c]) grp = c;
        first[c] = grp;
    }

    uint32_t count = 0;
    for (idx_t k = 1; k <= N; ++k) {
        if (first[k] == k) rk[k] = ++count;
        else rk[k] = rk[first[k]];
    }

    A329035_g1 = NULL;
    A329035_g2 = NULL;
    free(spf); free(pi); free(primes); free(mu);
    free(h1); free(h2); free(g1); free(g2);
    free(ord); free(first);
    return rk;
}

seq_t a(idx_t n)
{
    static uint32_t *rank = NULL;
    static idx_t cap = 0;

    if (n > cap) {
        idx_t nc = cap * 2;
        if (nc < n) nc = n;
        if (nc < 64) nc = 64;
        uint32_t *rk = A329035_build(nc);
        free(rank);
        rank = rk;
        cap = nc;
    }
    return (seq_t)rank[n];
}
