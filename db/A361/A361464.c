/*
 * A361464  Numbers k such that A135504(k+1) / A135504(k) is a multiple of 4.
 * https://oeis.org/A361464
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A135506(k) == 3 (mod 4), where
 *            A135506(k) = (k+1)/gcd(A135504(k), k+1); found by a sieve-style
 *            search using A135504 residues mod k+1
 * Range:     u8 n <= 54, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t A361464_gcd(uint32_t a, uint32_t b)
{
    while (b) { uint32_t t = a % b; a = b; b = t; }
    return a;
}

static uint32_t *A361464_terms = NULL;
static uint64_t A361464_count = 0;
static uint64_t A361464_limit = 0;

static void A361464_build(uint64_t L)
{
    uint32_t *mod = (uint32_t *)malloc((L + 3) * sizeof(uint32_t));
    uint32_t *out = (uint32_t *)malloc((L + 3) * sizeof(uint32_t));
    uint64_t cnt = 0;
    uint32_t m, j, k;
    if (!mod || !out) { free(mod); free(out); return; }
    for (m = 2; m <= (uint32_t)(L + 1); ++m) mod[m] = 1 % m;
    for (j = 2; j <= (uint32_t)L; ++j) {
        uint32_t g = A361464_gcd(mod[j], j);
        uint32_t h = j / g;
        for (m = j + 1; m <= (uint32_t)(L + 1); ++m) {
            uint32_t f = 1 + h;
            if (f >= m) f %= m;
            mod[m] = (uint32_t)(((uint64_t)mod[m] * f) % m);
        }
    }
    for (k = 1; k <= (uint32_t)L; ++k) {
        uint32_t M = k + 1;
        uint32_t g = A361464_gcd(mod[M], M);
        if (((M / g) & 3u) == 3u) out[cnt++] = k;
    }
    free(mod);
    free(A361464_terms);
    A361464_terms = out;
    A361464_count = cnt;
    A361464_limit = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A361464_count < (uint64_t)n) {
        uint64_t L = A361464_limit ? A361464_limit * 2 : 512;
        A361464_build(L);
        if (A361464_limit != L) return (seq_t)0;
    }
    return (seq_t)A361464_terms[n - 1];
}
