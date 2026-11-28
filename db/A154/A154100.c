/*
 * A154100  Numbers k with property that k^2 are nonzero square terms in
 *          A077116.
 * https://oeis.org/A154100
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over m >= 1 in increasing order; whenever d = m^3 -
 *            floor(sqrt(m^3))^2 = A077116(m) is a nonzero perfect square k^2,
 *            the next term is k (in order of m, duplicates kept)
 * Range:     u8 n <= 15, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned __int128 A154100_u128;

static uint64_t *A154100_ks = 0;
static size_t A154100_cnt = 0, A154100_cap = 0;
static uint64_t A154100_m = 0;          /* last m examined */
static uint64_t A154100_mask64 = 0;
static uint64_t A154100_mask63 = 0;

static void A154100_init(void)
{
    int i;
    for (i = 0; i < 64; i++) A154100_mask64 |= 1ULL << ((i * i) % 64);
    for (i = 0; i < 63; i++) A154100_mask63 |= 1ULL << ((i * i) % 63);
}

static int A154100_sqrt_if_square(uint64_t d, uint64_t *root)
{
    if (!((A154100_mask64 >> (d & 63)) & 1)) return 0;
    if (!((A154100_mask63 >> (d % 63)) & 1)) return 0;
    uint64_t r = (uint64_t)sqrt((double)d);
    while ((A154100_u128)r * r > d) r--;
    while ((A154100_u128)(r + 1) * (r + 1) <= d) r++;
    if ((A154100_u128)r * r != d) return 0;
    *root = r;
    return 1;
}

static void A154100_push(uint64_t k)
{
    if (A154100_cnt == A154100_cap) {
        size_t nc = A154100_cap ? 2 * A154100_cap : 64;
        uint64_t *p = (uint64_t *)realloc(A154100_ks, nc * sizeof(uint64_t));
        if (!p) return;
        A154100_ks = p;
        A154100_cap = nc;
    }
    A154100_ks[A154100_cnt++] = k;
}

static void A154100_extend(size_t need)
{
    while (A154100_cnt < need) {
        uint64_t m = ++A154100_m;
        A154100_u128 c = (A154100_u128)m * m * m;
        A154100_u128 y = (A154100_u128)sqrtl((long double)c);
        while (y * y > c) y--;
        while ((y + 1) * (y + 1) <= c) y++;
        uint64_t d = (uint64_t)(c - y * y);
        if (d == 0) continue;
        uint64_t k;
        if (A154100_sqrt_if_square(d, &k)) A154100_push(k);
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (!A154100_mask64) A154100_init();
    if (A154100_cnt < (size_t)n) A154100_extend((size_t)n);
    return (seq_t)A154100_ks[n - 1];
}
