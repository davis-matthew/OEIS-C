/*
 * A107768  Integers p*q*r such that p*q and q*r are both golden semiprimes
 *          (A108540). Integers p*q*r such that p = A108541(j), q = A108542(j)
 *          = A108541(k) and r = A108542(k).
 * https://oeis.org/A107768
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search/sieve. a(n) = n-th smallest p*q*r with p<q<r primes, q in
 *            {floor(phi*p), ceil(phi*p)} and r in {floor(phi*q), ceil(phi*q)}
 *            (A108540 chain); phi=(1+sqrt5)/2
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 14, u64 n <= 3017,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef unsigned __int128 gold3_u128;

static gold3_u128 *g3_keys = NULL;
static size_t g3_cnt = 0;
static uint64_t g3_P = 0;
static uint8_t *g3_comp = NULL;

static bool g3_isp(uint64_t x)
{
    if (x == 2) return true;
    if (x < 3 || (x & 1u) == 0) return false;
    return g3_comp[x >> 1] == 0;
}

/* floor(phi * p) exactly */
static uint64_t g3_floor_phi(uint64_t p)
{
    uint64_t v = 5ULL * p * p;
    uint64_t s = (uint64_t)sqrtl((long double)v);
    while (s * s > v) --s;
    while ((s + 1) * (s + 1) <= v) ++s;
    return (p + s) / 2;
}

static void g3_build(uint64_t P)
{
    uint64_t L = 3 * P + 20;
    size_t half = (size_t)(L / 2 + 2);
    g3_comp = (uint8_t *)calloc(half, 1);
    if (!g3_comp) exit(1);
    for (uint64_t i = 3; i * i <= L; i += 2)
        if (!g3_comp[i >> 1])
            for (uint64_t j = i * i; j <= L; j += 2 * i) g3_comp[j >> 1] = 1;

    size_t cap = 256;
    size_t cnt = 0;
    gold3_u128 *keys = (gold3_u128 *)malloc(cap * sizeof(gold3_u128));
    if (!keys) exit(1);

    for (uint64_t p = 2; p <= P; p = (p == 2) ? 3 : p + 2) {
        if (!g3_isp(p)) continue;
        uint64_t f1 = g3_floor_phi(p);
        for (uint64_t qi = 0; qi < 2; ++qi) {
            uint64_t q = f1 + qi;
            if (q <= p || !g3_isp(q)) continue;
            uint64_t f2 = g3_floor_phi(q);
            for (uint64_t ri = 0; ri < 2; ++ri) {
                uint64_t r = f2 + ri;
                if (r <= q || !g3_isp(r)) continue;
                if (cnt >= cap) {
                    cap *= 2;
                    keys = (gold3_u128 *)realloc(keys, cap * sizeof(gold3_u128));
                    if (!keys) exit(1);
                }
                keys[cnt++] = (gold3_u128)p * q * r;
            }
        }
    }
    free(g3_comp);
    g3_comp = NULL;

    /* insertion sort (data is nearly sorted) */
    for (size_t i = 1; i < cnt; ++i) {
        gold3_u128 k = keys[i];
        size_t j = i;
        while (j > 0 && keys[j - 1] > k) {
            keys[j] = keys[j - 1];
            --j;
        }
        keys[j] = k;
    }
    if (g3_keys) free(g3_keys);
    g3_keys = keys;
    g3_cnt = cnt;
    g3_P = P;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (g3_P == 0) g3_build(1000);
    for (;;) {
        gold3_u128 bound = (gold3_u128)(g3_P + 1) * (g3_P + 1) * (g3_P + 1);
        if ((uint64_t)g3_cnt >= n && g3_keys[n - 1] < bound)
            return (seq_t)g3_keys[n - 1];
        g3_build(g3_P * 2);
    }
}
