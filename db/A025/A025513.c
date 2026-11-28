/*
 * A025513  Exactly half of first a(n) terms of A022300 are 1's (not known to
 *          be infinite).
 * https://oeis.org/A025513
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th even m such that exactly m/2 of the first m terms of
 *            A022300 are 1's (found by generating A022300 and scanning the
 *            running count of 1's minus 2's for zeros)
 * Range:     u8 none, u16 n <= 441, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint8_t *g_buf = NULL;
static size_t g_len = 0, g_cap = 0;
static size_t g_run = 1;
static long long g_bal = 0;
static uint64_t *g_zeros = NULL;
static size_t g_zn = 0, g_zcap = 0;

static void g_push(uint8_t v)
{
    if (g_len == g_cap) {
        size_t nc = g_cap ? g_cap * 2 : 1024;
        uint8_t *t = (uint8_t *)realloc(g_buf, nc);
        if (!t) abort();
        g_buf = t;
        g_cap = nc;
    }
    g_buf[g_len++] = v;
    g_bal += (v == 1) ? 1 : -1;
    if (g_bal == 0) {
        if (g_zn == g_zcap) {
            size_t nc = g_zcap ? g_zcap * 2 : 64;
            uint64_t *t = (uint64_t *)realloc(g_zeros, nc * sizeof(uint64_t));
            if (!t) abort();
            g_zeros = t;
            g_zcap = nc;
        }
        g_zeros[g_zn++] = (uint64_t)g_len;
    }
}

static void g_step(void)
{
    uint8_t val = (g_run & 1) ? 1 : 2;
    size_t len;
    if (g_run == 1) len = 2;
    else if (g_run == 2) len = 1;
    else len = (g_buf[g_run - 3] == 1) ? 1 : 2;
    for (size_t i = 0; i < len; i++) g_push(val);
    g_run++;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (g_zn < (size_t)n) g_step();
    return (seq_t)g_zeros[(size_t)(n - 1)];
}
