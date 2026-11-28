/*
 * A325381  Lexicographically earliest sequence such that a(i) = a(j) =>
 *          A048250(i) = A048250(j) and A126795(i) = A126795(j) for all i, j.
 * https://oeis.org/A325381
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A048250(n), A126795(n)]; computed by scanning n and numbering
 *            distinct pairs in order of first appearance (cached)
 * Range:     u8 n <= 412, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

static void pair_calc(uint64_t n, uint64_t *s, uint64_t *g)
{
    uint64_t m = n, sum = 1, prod = 1;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            sum *= (p + 1);
            prod = (prod * ((p + 1) % n)) % n;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) {
        sum *= (m + 1);
        prod = (prod * ((m + 1) % n)) % n;
    }
    uint64_t x = n, y = prod;
    while (y) { uint64_t t = x % y; x = y; y = t; }
    *s = sum;
    *g = x;
}

static uint64_t *c_id = NULL, *c_s = NULL, *c_g = NULL;
static uint64_t cap_n = 0;

static void build_cache(uint64_t need)
{
    uint64_t cap = cap_n * 2;
    if (cap < need) cap = need;
    if (cap < 1024) cap = 1024;
    free(c_id); free(c_s); free(c_g);
    c_id = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
    c_s  = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
    c_g  = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
    uint64_t hs = 1;
    while (hs < 2 * cap) hs <<= 1;
    uint64_t *tab = (uint64_t *)calloc(hs, sizeof(uint64_t));
    uint64_t next = 0;
    for (uint64_t k = 1; k <= cap; ++k) {
        uint64_t s, g;
        pair_calc(k, &s, &g);
        c_s[k] = s; c_g[k] = g;
        uint64_t h = (s * 0x9E3779B97F4A7C15ULL) ^ (g * 0xC2B2AE3D27D4EB4FULL);
        h ^= h >> 29;
        h &= hs - 1;
        for (;;) {
            uint64_t e = tab[h];
            if (e == 0) {
                tab[h] = k;
                c_id[k] = ++next;
                break;
            }
            if (c_s[e] == s && c_g[e] == g) {
                c_id[k] = c_id[e];
                break;
            }
            h = (h + 1) & (hs - 1);
        }
    }
    free(tab);
    cap_n = cap;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if ((uint64_t)n > cap_n) build_cache((uint64_t)n);
    return (seq_t)c_id[n];
}
