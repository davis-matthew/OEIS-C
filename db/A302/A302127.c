/*
 * A302127  Primitive terms of A067808.
 * https://oeis.org/A302127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term of A067808 (k with sigma(k)^2 > 3*sigma(k^2))
 *            not divisible by any smaller term of A067808; computed by search
 *            with an spf sieve
 * Range:     u8 none, u16 n <= 80, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *A302127_spf = NULL;
static uint64_t A302127_lim = 0;
static uint64_t *A302127_prim = NULL;
static size_t A302127_cnt = 0, A302127_cap = 0;
static uint64_t A302127_k = 0;

static void A302127_build(uint64_t L)
{
    if (A302127_spf) free(A302127_spf);
    A302127_spf = (uint32_t *)malloc((size_t)(L + 1) * sizeof(uint32_t));
    A302127_lim = L;
    if (!A302127_spf) { A302127_lim = 0; return; }
    for (uint64_t i = 0; i <= L; i++) A302127_spf[i] = 0;
    for (uint64_t i = 2; i <= L; i++) {
        if (A302127_spf[i] == 0) {
            A302127_spf[i] = (uint32_t)i;
            if (i <= L / i)
                for (uint64_t j = i * i; j <= L; j += i)
                    if (A302127_spf[j] == 0) A302127_spf[j] = (uint32_t)i;
        }
    }
}

static int A302127_sat(uint64_t k)
{
    uint64_t n = k;
    __uint128_t s1 = 1, s2 = 1;
    while (n > 1) {
        uint64_t p = A302127_spf[n];
        unsigned e = 0;
        while (n % p == 0) { n /= p; e++; }
        __uint128_t t1 = 1, t2 = 1, pw = 1;
        for (unsigned i = 1; i <= 2 * e; i++) {
            pw *= p;
            t2 += pw;
            if (i == e) t1 = t2;
        }
        s1 *= t1;
        s2 *= t2;
    }
    return s1 * s1 > s2 * 3;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A302127_cnt < (size_t)n) {
        A302127_k++;
        uint64_t k = A302127_k;
        if (k > A302127_lim) {
            uint64_t L = A302127_lim ? A302127_lim * 2 : 1u << 20;
            while (L < k) L *= 2;
            A302127_build(L);
            if (!A302127_spf) { A302127_k--; return (seq_t)0; }
        }
        if (k < 2 || !A302127_sat(k)) continue;
        int prim = 1;
        for (size_t i = 0; i < A302127_cnt; i++)
            if (k % A302127_prim[i] == 0) { prim = 0; break; }
        if (!prim) continue;
        if (A302127_cnt == A302127_cap) {
            size_t nc = A302127_cap ? A302127_cap * 2 : 64;
            uint64_t *t = (uint64_t *)realloc(A302127_prim, nc * sizeof(uint64_t));
            if (!t) { A302127_k--; return (seq_t)0; }
            A302127_prim = t;
            A302127_cap = nc;
        }
        A302127_prim[A302127_cnt++] = k;
    }
    return (seq_t)A302127_prim[n - 1];
}
