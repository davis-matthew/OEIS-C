/*
 * A293223  Restricted growth sequence transform of A293221, a product formed
 *          from the 1-digits present in the ternary expansion of proper
 *          divisors of n.
 * https://oeis.org/A293223
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of A293221: a(n) = 1 + number of distinct
 *            values among A293221(1..n) first seen before the first
 *            occurrence of A293221(n); A293221(n) = Product_{d|n, d<n}
 *            A019565(A289813(d)). Values are compared as prime-exponent
 *            vectors, so they never overflow
 * Range:     u8 n <= 639, u16 n <= 19683, u32 n <= 19683, u64 n <= 19683,
 *            u128 n <= 19683, big any n
 * Validated: full, pass, 19683 terms through n = 19683 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A293223_W 24

static uint32_t *A293223_lab = 0;
static idx_t A293223_cached = 0;

static void A293223_build(idx_t N)
{
    size_t n = (size_t)N;
    uint16_t *vec = (uint16_t *)calloc((n + 1) * A293223_W, sizeof(uint16_t));
    uint32_t *lab = (uint32_t *)calloc(n + 1, sizeof(uint32_t));
    size_t tsz = 1;
    uint32_t *tab;
    size_t d, m;
    uint32_t cnt = 0;
    while (tsz < 2 * n + 2) tsz <<= 1;
    tab = (uint32_t *)calloc(tsz, sizeof(uint32_t));

    for (d = 1; d <= n; d++) {
        uint16_t f[A293223_W];
        size_t x = d;
        unsigned k = 0;
        memset(f, 0, sizeof(f));
        while (x != 0 && k < A293223_W) {
            if (x % 3 == 1) f[k] = 1;
            x /= 3;
            k++;
        }
        for (m = 2 * d; m <= n; m += d) {
            uint16_t *v = vec + m * A293223_W;
            unsigned j;
            for (j = 0; j < A293223_W; j++) v[j] = (uint16_t)(v[j] + f[j]);
        }
    }

    for (m = 1; m <= n; m++) {
        uint16_t *v = vec + m * A293223_W;
        uint64_t h = 1469598103934665603ULL;
        size_t pos;
        unsigned j;
        for (j = 0; j < A293223_W; j++) {
            h ^= v[j];
            h *= 1099511628211ULL;
        }
        pos = (size_t)(h ^ (h >> 29)) & (tsz - 1);
        for (;;) {
            uint32_t e = tab[pos];
            if (e == 0) {
                cnt++;
                tab[pos] = (uint32_t)m;
                lab[m] = cnt;
                break;
            }
            if (memcmp(vec + (size_t)e * A293223_W, v, A293223_W * sizeof(uint16_t)) == 0) {
                lab[m] = lab[e];
                break;
            }
            pos = (pos + 1) & (tsz - 1);
        }
    }
    free(vec);
    free(tab);
    free(A293223_lab);
    A293223_lab = lab;
    A293223_cached = N;
}

seq_t a(idx_t n)
{
    if (n > A293223_cached) {
        idx_t t = A293223_cached * 2;
        if (t < n) t = n;
        if (t < 1024) t = 1024;
        A293223_build(t);
    }
    return (seq_t)A293223_lab[n];
}
