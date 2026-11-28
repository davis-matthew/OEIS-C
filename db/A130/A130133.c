/*
 * A130133  Terms in A015922 not divisible by 3.
 * https://oeis.org/A130133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve search. a(n) = n-th k with 3 does not divide k and 2^k ==
 *            8 (mod k). Every odd prime p | k (p != 3) satisfies k = p*j with
 *            j == 3 (mod ord_p(2)), j >= 3+ord_p(2); candidates are sieved
 *            from these progressions and then verified exactly
 * Range:     u8 n <= 5, u16 n <= 12, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static uint64_t A130133_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    if (m == 1) return 0;
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = (uint64_t)((unsigned __int128)r * b % m);
        b = (uint64_t)((unsigned __int128)b * b % m);
        e >>= 1;
    }
    return r;
}

static uint64_t A130133_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static uint64_t *A130133_terms = NULL;
static size_t A130133_cnt = 0;
static size_t A130133_cap = 0;

static void A130133_push(uint64_t v)
{
    if (A130133_cnt == A130133_cap) {
        size_t nc = A130133_cap ? A130133_cap * 2 : 64;
        uint64_t *t = (uint64_t *)realloc(A130133_terms, nc * sizeof(uint64_t));
        if (!t) abort();
        A130133_terms = t;
        A130133_cap = nc;
    }
    A130133_terms[A130133_cnt++] = v;
}

/* compute all terms <= L */
static void A130133_compute(uint64_t L)
{
    A130133_cnt = 0;
    uint64_t lim = L / 5;
    /* odd-only bit sieve of primes up to lim */
    size_t nbits = (size_t)(lim / 2 + 1);
    uint8_t *comp = (uint8_t *)calloc(nbits / 8 + 1, 1);
    if (!comp) abort();
    for (uint64_t i = 3; i * i <= lim; i += 2) {
        if (comp[(i >> 1) >> 3] & (1u << ((i >> 1) & 7))) continue;
        for (uint64_t j = i * i; j <= lim; j += 2 * i)
            comp[(j >> 1) >> 3] |= (uint8_t)(1u << ((j >> 1) & 7));
    }

    /* progressions (p, step, next) */
    size_t pcap = 1024, pcnt = 0;
    uint64_t *pp = (uint64_t *)malloc(pcap * sizeof(uint64_t));
    uint64_t *ps = (uint64_t *)malloc(pcap * sizeof(uint64_t));
    uint64_t *pn = (uint64_t *)malloc(pcap * sizeof(uint64_t));
    if (!pp || !ps || !pn) abort();

    for (uint64_t p = 5; p <= lim; p += 2) {
        if (comp[(p >> 1) >> 3] & (1u << ((p >> 1) & 7))) continue;
        uint64_t T = L / p;
        if (T < 4) continue;
        T -= 3;
        uint64_t x = 1, d = 0;
        for (uint64_t t = 1; t <= T; ++t) {
            x <<= 1;
            if (x >= p) x -= p;
            if (x == 1) { d = t; break; }
        }
        if (d == 0 || d % 3 == 0) continue;
        if (pcnt == pcap) {
            pcap *= 2;
            pp = (uint64_t *)realloc(pp, pcap * sizeof(uint64_t));
            ps = (uint64_t *)realloc(ps, pcap * sizeof(uint64_t));
            pn = (uint64_t *)realloc(pn, pcap * sizeof(uint64_t));
            if (!pp || !ps || !pn) abort();
        }
        pp[pcnt] = p;
        ps[pcnt] = p * d;
        pn[pcnt] = p * (3 + d);
        pcnt++;
    }
    free(comp);

    const uint64_t B = (uint64_t)1 << 18;
    uint64_t *g = (uint64_t *)malloc((size_t)B * sizeof(uint64_t));
    if (!g) abort();
    for (uint64_t lo = 1; lo <= L; lo += B) {
        uint64_t hi = lo + B;
        if (hi > L + 1) hi = L + 1;
        for (uint64_t i = 0; i < hi - lo; ++i) g[i] = 1;
        for (size_t q = 0; q < pcnt; ++q) {
            uint64_t nx = pn[q];
            while (nx < hi) {
                g[nx - lo] *= pp[q];
                nx += ps[q];
            }
            pn[q] = nx;
        }
        for (uint64_t k = lo; k < hi; ++k) {
            if (k % 3 == 0) continue;
            uint64_t m = k;
            int v = 0;
            while ((m & 1) == 0) { m >>= 1; ++v; }
            if (v > 3) continue;
            uint64_t gk = g[k - lo];
            if (gk != m) {
                if (gk == 1 || m % gk != 0) continue;
                uint64_t r = m / gk;
                while (r > 1) {
                    uint64_t h = A130133_gcd(r, gk);
                    if (h == 1) break;
                    r /= h;
                }
                if (r != 1) continue;
            }
            if (A130133_powmod(2, k, k) == 8 % k)
                A130133_push(k);
        }
    }
    free(g);
    free(pp); free(ps); free(pn);
}

seq_t a(idx_t n)
{
    static uint64_t L = 0;
    if (n == 0) return 0;
    while (A130133_cnt < (size_t)n) {
        L = L ? L * 4 : ((uint64_t)1 << 20);
        A130133_compute(L);
    }
    return (seq_t)A130133_terms[n - 1];
}
