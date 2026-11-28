/*
 * A324481  Index of first occurrence of n in the spiral shown in A274641.
 * https://oeis.org/A324481
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of first occurrence of n in the square spiral where
 *            each cell (spiral order: right, up, left, down) holds the least
 *            nonnegative integer not already present in its row, column, or
 *            either diagonal; computed by simulation
 * Range:     u8 n <= 25, u16 n <= 223, u32 n <= 223, u64 n <= 223,
 *            u128 n <= 223, big any n
 * Validated: full, pass, 224 terms through n = 223 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *g_first = 0;
static size_t g_V = 0;
static long g_R = 0;

static void build(long R)
{
    long S = 2 * R + 1;
    long D = 4 * R + 1;
    size_t V = (size_t)(6 * R + 8);
    size_t W = V / 64 + 1;
    uint64_t *rows = (uint64_t *)calloc((size_t)S * W, sizeof(uint64_t));
    uint64_t *cols = (uint64_t *)calloc((size_t)S * W, sizeof(uint64_t));
    uint64_t *d1 = (uint64_t *)calloc((size_t)D * W, sizeof(uint64_t));
    uint64_t *d2 = (uint64_t *)calloc((size_t)D * W, sizeof(uint64_t));
    uint64_t *first = (uint64_t *)malloc(V * W * 0 + (V + 64) * sizeof(uint64_t));
    size_t i;
    for (i = 0; i < V + 64; i++) first[i] = UINT64_MAX;

    long x = 0, y = 0;
    uint64_t k = 0;
    int dir = 0;
    long len = 1;
    int done = 0;
    static const int dx[4] = {1, 0, -1, 0};
    static const int dy[4] = {0, 1, 0, -1};
    while (!done) {
        int rep;
        for (rep = 0; rep < 2 && !done; rep++) {
            long s;
            for (s = 0; s < len; s++) {
                if (x < -R || x > R || y < -R || y > R) { done = 1; break; }
                uint64_t *a = rows + (size_t)(y + R) * W;
                uint64_t *b = cols + (size_t)(x + R) * W;
                uint64_t *c = d1 + (size_t)(x - y + 2 * R) * W;
                uint64_t *d = d2 + (size_t)(x + y + 2 * R) * W;
                size_t w;
                size_t val = 0;
                for (w = 0; w < W; w++) {
                    uint64_t m = ~(a[w] | b[w] | c[w] | d[w]);
                    if (m) {
                        int bit = 0;
                        while (!((m >> bit) & 1)) bit++;
                        val = w * 64 + (size_t)bit;
                        break;
                    }
                }
                a[val / 64] |= (uint64_t)1 << (val % 64);
                b[val / 64] |= (uint64_t)1 << (val % 64);
                c[val / 64] |= (uint64_t)1 << (val % 64);
                d[val / 64] |= (uint64_t)1 << (val % 64);
                if (first[val] == UINT64_MAX) first[val] = k;
                k++;
                x += dx[dir];
                y += dy[dir];
            }
            if (!done) dir = (dir + 1) & 3;
        }
        len++;
    }
    free(rows); free(cols); free(d1); free(d2);
    /* Values first seen are only trusted if smaller than any value that could still be new;
       first occurrences are in increasing order of value, so entries up to the first gap are valid. */
    if (g_first) free(g_first);
    g_first = first;
    g_V = V;
    g_R = R;
}

seq_t a(idx_t n)
{
    if (g_R == 0) build(32);
    for (;;) {
        if (n < g_V && g_first[n] != UINT64_MAX) {
            /* valid only if the spiral covered a full square ring region; accept when
               a later value has also been found or value is small relative to R */
            if ((uint64_t)n + 1 < g_V && g_first[n + 1] != UINT64_MAX)
                return (seq_t)g_first[n];
        }
        build(g_R * 2);
    }
}
