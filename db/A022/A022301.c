/*
 * A022301  Index of n-th 1 in A022300.
 * https://oeis.org/A022301
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the (n+1)-th 1 in A022300 (1-indexed), found
 *            by generating A022300 (a search/simulation)
 * Range:     u8 n <= 51, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *g_seq = NULL;
static size_t g_len = 0, g_cap = 0;
static uint64_t *g_ones = NULL;
static size_t g_nones = 0, g_ocap = 0;
static uint64_t g_run = 1;

static void A022301_push(unsigned char v, int cnt)
{
    for (int i = 0; i < cnt; ++i) {
        if (g_len == g_cap) {
            g_cap = g_cap ? g_cap * 2 : 1024;
            g_seq = (unsigned char *)realloc(g_seq, g_cap);
            if (!g_seq) abort();
        }
        g_seq[g_len++] = v;
        if (v == 1) {
            if (g_nones == g_ocap) {
                g_ocap = g_ocap ? g_ocap * 2 : 1024;
                g_ones = (uint64_t *)realloc(g_ones, g_ocap * sizeof(uint64_t));
                if (!g_ones) abort();
            }
            g_ones[g_nones++] = (uint64_t)g_len; /* 1-indexed position */
        }
    }
}

seq_t a(idx_t n)
{
    while (g_nones <= (size_t)n) {
        unsigned char v = (g_run & 1) ? 1 : 2;
        int len;
        if (g_run == 1) len = 2;
        else if (g_run == 2) len = 1;
        else len = (g_seq[g_run - 3] == 1) ? 1 : 2;
        A022301_push(v, len);
        ++g_run;
    }
    return (seq_t)g_ones[(size_t)n];
}
