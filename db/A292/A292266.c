/*
 * A292266  Restricted growth sequence transform of A292265; a filter related
 *          to Shevelev's algorithm for computing A002326.
 * https://oeis.org/A292266
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A292265, i.e.
 *            a(n) = k where A292265(n) is the k-th distinct value in order of
 *            first appearance (A292265(n) encoded by per-bit counts of the
 *            exponents v from Shevelev's algorithm)
 * Range:     u8 n <= 285, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32769 terms through n = 32768 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *R_dh = 0;      /* distinct hashes */
static uint32_t *R_rgs = 0;     /* computed terms */
static size_t R_nd = 0, R_dcap = 0, R_done = 0, R_cap = 0;

static uint64_t R_mix(uint64_t x)
{
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static uint64_t R_key(uint64_t n)
{
    uint64_t N = n * 2 + 1;
    uint64_t t = 1;
    uint64_t cnt[64];
    int j;
    for (j = 0; j < 64; j++) cnt[j] = 0;
    for (;;) {
        t += N;
        unsigned v = 0;
        while ((t & 1u) == 0) { t >>= 1; ++v; }
        for (j = 0; v != 0 && j < 64; j++, v >>= 1)
            if (v & 1u) cnt[j]++;
        if (t == 1) break;
    }
    uint64_t h = 0x1234567ULL;
    for (j = 0; j < 64; j++)
        h = R_mix(h ^ R_mix(cnt[j] * 64 + (uint64_t)j));
    return h;
}

seq_t a(idx_t n)
{
    size_t target = (size_t)n;
    if (target >= R_cap) {
        size_t nc = R_cap ? R_cap : 1024;
        while (nc <= target) nc *= 2;
        R_rgs = (uint32_t *)realloc(R_rgs, nc * sizeof(uint32_t));
        R_cap = nc;
    }
    while (R_done <= target) {
        uint64_t h = R_key((uint64_t)R_done);
        size_t j;
        for (j = 0; j < R_nd; j++)
            if (R_dh[j] == h) break;
        if (j == R_nd) {
            if (R_nd >= R_dcap) {
                R_dcap = R_dcap ? R_dcap * 2 : 1024;
                R_dh = (uint64_t *)realloc(R_dh, R_dcap * sizeof(uint64_t));
            }
            R_dh[R_nd++] = h;
        }
        R_rgs[R_done] = (uint32_t)(j + 1);
        R_done++;
    }
    return (seq_t)R_rgs[target];
}
