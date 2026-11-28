/*
 * A081214  Least m such that A081212(m) = n.
 * https://oeis.org/A081214
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least m with A081212(m) = n; found by an ascending
 *            segmented sieve computing A081210(m) (product of p for p||m,
 *            else largest squarefree <= p^e) and depth(m) = 1 +
 *            depth(step(m)) until a squarefree fixed point
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

#define A081214_S 65536u
#define A081214_NP 6542
#define A081214_E 33

static uint32_t A081214_pr[A081214_NP + 8];
static int A081214_npr = 0;
static uint32_t A081214_cache[A081214_NP + 8][A081214_E];
static uint8_t *A081214_dep = 0;
static uint64_t A081214_cap = 0;
static uint64_t A081214_lo = 1;
static uint64_t A081214_found[64];
static bool A081214_init = false;
static uint32_t A081214_st[A081214_S];
static uint32_t A081214_pd[A081214_S];

static void A081214_setup(void)
{
    static uint8_t comp[65537];
    for (uint32_t i = 2; i <= 65536; i++) {
        if (!comp[i]) {
            A081214_pr[A081214_npr++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= 65536; j += i) comp[j] = 1;
        }
    }
    for (int i = 0; i < 64; i++) A081214_found[i] = 0;
    A081214_found[0] = 1;
    A081214_cap = 1 << 20;
    A081214_dep = (uint8_t *)calloc((size_t)A081214_cap, 1);
    A081214_init = true;
}

static bool A081214_sqfree(uint64_t k)
{
    for (int i = 0; i < A081214_npr; i++) {
        uint64_t d = A081214_pr[i];
        if (d * d > k) break;
        if (k % (d * d) == 0) return false;
    }
    return true;
}

static uint32_t A081214_F(int pi, int e, uint64_t pe)
{
    if (e < A081214_E && A081214_cache[pi][e]) return A081214_cache[pi][e];
    uint64_t k = pe;
    while (!A081214_sqfree(k)) --k;
    if (e < A081214_E) A081214_cache[pi][e] = (uint32_t)k;
    return (uint32_t)k;
}

static void A081214_segment(void)
{
    uint64_t lo = A081214_lo, hi = lo + A081214_S;
    if (hi > A081214_cap) {
        uint64_t nc = A081214_cap;
        while (nc < hi) nc *= 2;
        A081214_dep = (uint8_t *)realloc(A081214_dep, (size_t)nc);
        for (uint64_t i = A081214_cap; i < nc; i++) A081214_dep[i] = 0;
        A081214_cap = nc;
    }
    for (uint32_t i = 0; i < A081214_S; i++) { A081214_st[i] = 1; A081214_pd[i] = 1; }
    for (int pi = 0; pi < A081214_npr; pi++) {
        uint64_t p = A081214_pr[pi];
        if (p * p > hi - 1) break;
        uint64_t first = ((lo + p - 1) / p) * p;
        uint64_t q = first / p;
        uint64_t t = q % p;
        for (uint64_t j = first - lo; j < A081214_S; j += p) {
            if (t != 0) {
                A081214_st[j] *= (uint32_t)p;
                A081214_pd[j] *= (uint32_t)p;
            }
            if (++t == p) t = 0;
        }
        uint64_t p2 = p * p;
        uint64_t f2 = ((lo + p2 - 1) / p2) * p2;
        for (uint64_t m = f2; m < hi; m += p2) {
            uint64_t x = m / p2, pe = p2;
            int e = 2;
            while (x % p == 0) { x /= p; pe *= p; e++; }
            uint32_t j = (uint32_t)(m - lo);
            A081214_st[j] *= A081214_F(pi, e, pe);
            A081214_pd[j] *= (uint32_t)pe;
        }
    }
    for (uint32_t i = 0; i < A081214_S; i++) {
        uint64_t m = lo + i;
        uint32_t rem = (uint32_t)(m / A081214_pd[i]);
        uint32_t s = A081214_st[i];
        if (rem > 1) s *= rem;
        unsigned d = 0;
        if (s != m) d = (unsigned)A081214_dep[s] + 1;
        if (d > 255) d = 255;
        A081214_dep[m] = (uint8_t)d;
        if (d < 64 && A081214_found[d] == 0) A081214_found[d] = m;
    }
    A081214_lo = hi;
}

seq_t a(idx_t n)
{
    if (!A081214_init) A081214_setup();
    if (n >= 64) return 0;
    while (A081214_found[n] == 0 && A081214_lo < 4000000000ULL) A081214_segment();
    return (seq_t)A081214_found[n];
}
