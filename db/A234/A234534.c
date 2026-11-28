/*
 * A234534  Terms of the cycles reached after iterations of
 *          numerator(sigma(n)/n) = A017665(n).
 * https://oeis.org/A234534
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th smallest term lying on a cycle of x -> A017665(x) =
 *            sigma(x)/gcd(x,sigma(x)); computed by a sieve on 1..L, building
 *            the functional graph and finding its cycles
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 13, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A234534_L 200000u

static uint32_t *A234534_terms = NULL;
static size_t A234534_cnt = 0;
static int A234534_done = 0;

static uint64_t A234534_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void A234534_build(void)
{
    const uint32_t L = A234534_L;
    uint64_t *sg = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    uint32_t *f = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *vis = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    unsigned char *cyc = (unsigned char *)calloc((size_t)L + 1, 1);
    uint32_t d, j, s;
    size_t cnt = 0;

    for (d = 1; d <= L; ++d)
        for (j = d; j <= L; j += d)
            sg[j] += d;
    for (j = 1; j <= L; ++j) {
        uint64_t g = A234534_gcd(j, sg[j]);
        uint64_t v = sg[j] / g;
        f[j] = (v <= L) ? (uint32_t)v : 0;
    }
    for (s = 1; s <= L; ++s) {
        uint32_t x = s;
        while (x != 0 && vis[x] == 0) {
            vis[x] = s;
            x = f[x];
        }
        if (x != 0 && vis[x] == s) {
            uint32_t y = x;
            do {
                cyc[y] = 1;
                y = f[y];
            } while (y != x);
        }
    }
    for (j = 1; j <= L; ++j)
        if (cyc[j]) ++cnt;
    A234534_terms = (uint32_t *)malloc((cnt + 1) * sizeof(uint32_t));
    A234534_cnt = 0;
    for (j = 1; j <= L; ++j)
        if (cyc[j]) A234534_terms[A234534_cnt++] = j;
    free(sg); free(f); free(vis); free(cyc);
    A234534_done = 1;
}

seq_t a(idx_t n)
{
    if (!A234534_done) A234534_build();
    if (n == 0 || (size_t)n > A234534_cnt) return (seq_t)0;
    return (seq_t)A234534_terms[(size_t)(n - 1)];
}
