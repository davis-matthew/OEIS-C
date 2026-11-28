/*
 * A372322  a(n) = A010846(A372111(n)).
 * https://oeis.org/A372322
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A010846(A372111(n)), where A372111 holds the partial sums
 *            of b(1) = 1, b(2) = 2, and for n > 2, b(n) = the smallest unused
 *            k with rad(k) | A372111(n-1). The code builds A372111 step by
 *            step, searching for each b(n). A010846(x) is the count of m <= x
 *            whose primes all divide x; the code find...
 * Range:     u8 n <= 79, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

/* ---------- 64-bit primality and factoring ---------- */

static uint64_t A372322_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A372322_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A372322_mulmod(r, b, m);
        b = A372322_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A372322_isprime(uint64_t n)
{
    static const uint64_t bases[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return false;
    for (int i = 0; i < 12; ++i) {
        if (n % bases[i] == 0) return n == bases[i];
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i) {
        uint64_t x = A372322_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = A372322_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t A372322_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t A372322_rho(uint64_t n)
{
    if ((n & 1) == 0) return 2;
    for (uint64_t c = 1;; ++c) {
        uint64_t x = 2, y = 2, d = 1;
        while (d == 1) {
            x = (A372322_mulmod(x, x, n) + c) % n;
            y = (A372322_mulmod(y, y, n) + c) % n;
            y = (A372322_mulmod(y, y, n) + c) % n;
            d = A372322_gcd(x > y ? x - y : y - x, n);
        }
        if (d != n) return d;
    }
}

static void A372322_addprime(uint64_t p, uint64_t *pr, int *k)
{
    for (int i = 0; i < *k; ++i) if (pr[i] == p) return;
    pr[(*k)++] = p;
}

static void A372322_factor_rec(uint64_t n, uint64_t *pr, int *k)
{
    if (n == 1) return;
    if (A372322_isprime(n)) { A372322_addprime(n, pr, k); return; }
    uint64_t d = A372322_rho(n);
    A372322_factor_rec(d, pr, k);
    A372322_factor_rec(n / d, pr, k);
}

/* distinct prime factors of n */
static int A372322_primes_of(uint64_t n, uint64_t *pr)
{
    int k = 0;
    for (uint64_t p = 2; p < 1000 && p * p <= n; ++p) {
        if (n % p == 0) {
            pr[k++] = p;
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) A372322_factor_rec(n, pr, &k);
    return k;
}

/* ---------- counting / enumerating regular numbers ---------- */

static uint64_t A372322_count(uint64_t x, const uint64_t *pr, int k, int idx, uint64_t cur)
{
    uint64_t c = 1;
    for (int i = idx; i < k; ++i) {
        uint64_t m = cur;
        while (m <= x / pr[i]) {
            m *= pr[i];
            c += A372322_count(x, pr, k, i + 1, m);
        }
    }
    return c;
}

/* ---------- used-set hash ---------- */

static uint64_t *A372322_hash = NULL;
static size_t A372322_hcap = 0, A372322_hcnt = 0;

static bool A372322_hhas(uint64_t v)
{
    size_t mask = A372322_hcap - 1;
    size_t h = (size_t)((v * 0x9E3779B97F4A7C15ULL) >> 20) & mask;
    while (A372322_hash[h]) {
        if (A372322_hash[h] == v) return true;
        h = (h + 1) & mask;
    }
    return false;
}

static void A372322_hins_raw(uint64_t v)
{
    size_t mask = A372322_hcap - 1;
    size_t h = (size_t)((v * 0x9E3779B97F4A7C15ULL) >> 20) & mask;
    while (A372322_hash[h]) {
        if (A372322_hash[h] == v) return;
        h = (h + 1) & mask;
    }
    A372322_hash[h] = v;
    A372322_hcnt++;
}

static void A372322_hins(uint64_t v)
{
    if (2 * (A372322_hcnt + 1) > A372322_hcap) {
        size_t oc = A372322_hcap;
        uint64_t *old = A372322_hash;
        A372322_hcap = oc ? oc * 2 : 1024;
        A372322_hash = (uint64_t *)calloc(A372322_hcap, sizeof(uint64_t));
        A372322_hcnt = 0;
        for (size_t i = 0; i < oc; ++i) if (old[i]) A372322_hins_raw(old[i]);
        free(old);
    }
    A372322_hins_raw(v);
}

/* smallest unused regular number <= B; 0 if none */
static void A372322_minunused(uint64_t B, const uint64_t *pr, int k, int idx,
                              uint64_t cur, uint64_t *best)
{
    if (cur < *best && !A372322_hhas(cur)) *best = cur;
    for (int i = idx; i < k; ++i) {
        uint64_t m = cur;
        while (m <= B / pr[i]) {
            m *= pr[i];
            if (m >= *best) break;
            A372322_minunused(B, pr, k, i + 1, m, best);
        }
    }
}

/* ---------- sequence state ---------- */

static uint64_t *A372322_S = NULL;   /* S[i] = A372111(i+1) */
static size_t A372322_len = 0, A372322_cap = 0;

static void A372322_extend(size_t want)
{
    if (A372322_len == 0) {
        A372322_cap = 64;
        A372322_S = (uint64_t *)malloc(A372322_cap * sizeof(uint64_t));
        A372322_S[0] = 1; A372322_S[1] = 3;
        A372322_len = 2;
        A372322_hins(1); A372322_hins(2);
    }
    uint64_t pr[64];
    while (A372322_len < want) {
        uint64_t S = A372322_S[A372322_len - 1];
        int k = A372322_primes_of(S, pr);
        uint64_t B = 64, t = 0;
        for (;;) {
            uint64_t best = UINT64_MAX;
            A372322_minunused(B, pr, k, 0, 1, &best);
            if (best != UINT64_MAX) { t = best; break; }
            if (B > UINT64_MAX / 2) B = UINT64_MAX; else B *= 2;
        }
        A372322_hins(t);
        if (A372322_len == A372322_cap) {
            A372322_cap *= 2;
            A372322_S = (uint64_t *)realloc(A372322_S, A372322_cap * sizeof(uint64_t));
        }
        A372322_S[A372322_len++] = S + t;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A372322_extend((size_t)n);
    uint64_t x = A372322_S[n - 1];
    uint64_t pr[64];
    int k = A372322_primes_of(x, pr);
    return (seq_t)A372322_count(x, pr, k, 0, 1);
}
