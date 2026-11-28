/*
 * A365393  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A364492(i) = A364492(j) for all i, j >= 0, where A364492(n) is
 *          the denominator of n / A163511(n).
 * https://oeis.org/A365393
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of A364492, where
 *            A364492(n) = A163511(n)/gcd(n, A163511(n)); a(n) = 1 + number of
 *            distinct earlier-first-seen values, computed by comparing
 *            exponent vectors of A364492(m) over m = 0..n
 * Range:     u8 n <= 696, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A365393_K 64

static unsigned A365393_P[A365393_K];
static int A365393_pinit = 0;

static void A365393_init_primes(void)
{
    if (A365393_pinit) return;
    unsigned cnt = 0, c = 2;
    while (cnt < A365393_K) {
        int ok = 1;
        for (unsigned d = 2; d * d <= c; ++d)
            if (c % d == 0) { ok = 0; break; }
        if (ok) A365393_P[cnt++] = c;
        ++c;
    }
    A365393_pinit = 1;
}

/* exponent vector of A364492(n) over the first 64 primes */
static void A365393_key(uint64_t n, uint8_t *e)
{
    memset(e, 0, A365393_K);
    if (n == 0) return;
    unsigned pos[64];
    unsigned r = 0, bp = 1;
    uint64_t t = n;
    while (t) {
        if (t & 1) pos[r++] = bp;
        ++bp;
        t >>= 1;
    }
    unsigned prev = 0;
    for (unsigned i = 0; i < r; ++i) {
        e[i] = (uint8_t)(pos[i] - prev - 1);
        prev = pos[i];
    }
    e[r - 1]++;
    for (unsigned i = 0; i < r; ++i) {
        unsigned q = A365393_P[i];
        unsigned v = 0;
        uint64_t u = n;
        while (u % q == 0) { u /= q; ++v; }
        unsigned m = e[i] < v ? e[i] : v;
        e[i] = (uint8_t)(e[i] - m);
    }
}

static uint64_t A365393_hash(const uint8_t *e)
{
    uint64_t h = 1469598103934665603ULL;
    for (unsigned i = 0; i < A365393_K; ++i) {
        h ^= e[i];
        h *= 1099511628211ULL;
    }
    return h;
}

static uint32_t *A365393_vals = 0;
static uint8_t *A365393_keys = 0;
static int32_t *A365393_tab = 0;
static size_t A365393_tabsz = 0;
static size_t A365393_done = 0;
static size_t A365393_cap = 0;
static size_t A365393_nkeys = 0;

static void A365393_rebuild(size_t newcap)
{
    size_t sz = 16;
    while (sz < newcap * 2) sz <<= 1;
    free(A365393_tab);
    A365393_tab = (int32_t *)malloc(sz * sizeof(int32_t));
    for (size_t i = 0; i < sz; ++i) A365393_tab[i] = -1;
    A365393_tabsz = sz;
    for (size_t k = 0; k < A365393_nkeys; ++k) {
        size_t h = (size_t)(A365393_hash(A365393_keys + k * A365393_K) & (sz - 1));
        while (A365393_tab[h] >= 0) h = (h + 1) & (sz - 1);
        A365393_tab[h] = (int32_t)k;
    }
}

seq_t a(idx_t n)
{
    A365393_init_primes();
    size_t need = (size_t)n + 1;
    if (need > A365393_cap) {
        size_t nc = A365393_cap ? A365393_cap : 1024;
        while (nc < need) nc <<= 1;
        A365393_vals = (uint32_t *)realloc(A365393_vals, nc * sizeof(uint32_t));
        A365393_keys = (uint8_t *)realloc(A365393_keys, nc * A365393_K);
        A365393_cap = nc;
        A365393_rebuild(nc);
    }
    uint8_t e[A365393_K];
    while (A365393_done < need) {
        uint64_t m = (uint64_t)A365393_done;
        A365393_key(m, e);
        size_t h = (size_t)(A365393_hash(e) & (A365393_tabsz - 1));
        int found = -1;
        while (A365393_tab[h] >= 0) {
            if (memcmp(A365393_keys + (size_t)A365393_tab[h] * A365393_K, e, A365393_K) == 0) {
                found = A365393_tab[h];
                break;
            }
            h = (h + 1) & (A365393_tabsz - 1);
        }
        if (found < 0) {
            memcpy(A365393_keys + A365393_nkeys * A365393_K, e, A365393_K);
            A365393_tab[h] = (int32_t)A365393_nkeys;
            found = (int)A365393_nkeys;
            ++A365393_nkeys;
        }
        A365393_vals[m] = (uint32_t)(found + 1);
        ++A365393_done;
    }
    return (seq_t)A365393_vals[(size_t)n];
}
