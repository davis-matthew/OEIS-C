/*
 * A361939  Inverse permutation to A361748.
 * https://oeis.org/A361939
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A361748(k) = n. Computed by simulating the
 *            greedy triangle (each row r starts with the smallest unused m
 *            and takes the first r unused multiples of m), recording the
 *            position of every value <= L, until all values <= L are placed
 * Range:     u8 n <= 46, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *g_pos = NULL;    /* g_pos[v] = index k with A361748(k) = v, v <= g_lim */
static idx_t g_lim = 0;

static uint8_t *g_bits = NULL;    /* bitmap of used values */
static uint64_t g_bits_cap = 0;   /* number of addressable values (bits) */

static void g_ensure_bits(uint64_t v)
{
    if (v < g_bits_cap) return;
    uint64_t nc = g_bits_cap ? g_bits_cap : 4096;
    while (nc <= v) nc *= 2;
    size_t oldb = (size_t)(g_bits_cap / 8), newb = (size_t)(nc / 8);
    uint8_t *t = (uint8_t *)realloc(g_bits, newb);
    if (!t) exit(EXIT_FAILURE);
    memset(t + oldb, 0, newb - oldb);
    g_bits = t;
    g_bits_cap = nc;
}

static int g_is_used(uint64_t v)
{
    g_ensure_bits(v);
    return (g_bits[v >> 3] >> (v & 7)) & 1;
}

static void g_mark(uint64_t v, uint64_t idx)
{
    g_ensure_bits(v);
    g_bits[v >> 3] |= (uint8_t)(1u << (v & 7));
    if (v <= g_lim) g_pos[v] = idx;
}

static void g_simulate(idx_t lim)
{
    free(g_pos);
    free(g_bits);
    g_bits = NULL;
    g_bits_cap = 0;
    g_lim = lim;
    g_pos = (uint64_t *)calloc((size_t)lim + 1, sizeof(uint64_t));
    if (!g_pos) exit(EXIT_FAILURE);

    uint64_t count = 0, small = 1, row = 1;
    for (;;) {
        while (g_is_used(small)) ++small;
        if (small > lim) break;
        uint64_t m = small;
        g_mark(m, ++count);
        uint64_t filled = 1, k = 2;
        while (filled < row) {
            uint64_t v = m * k;
            if (!g_is_used(v)) {
                g_mark(v, ++count);
                ++filled;
            }
            ++k;
        }
        ++row;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > g_lim) {
        idx_t lim = g_lim ? g_lim * 2 : 64;
        if (lim < n) lim = n;
        g_simulate(lim);
    }
    return (seq_t)g_pos[n];
}
