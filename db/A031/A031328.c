/*
 * A031328  Position of n-th 3 in A031324.
 * https://oeis.org/A031328
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 3 in the concatenated decimal
 *            digits of 1, 2, 3, 5, 8, 13, 21, ... (A031324's digit stream,
 *            indexed from 1); computed by scanning big-integer Fibonacci
 *            digits
 * Range:     u8 n <= 31, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t *g_pos = NULL;
static size_t g_cnt = 0, g_pcap = 0;
static uint8_t *g_x = NULL, *g_y = NULL;
static size_t g_xl = 0, g_yl = 0, g_cap = 0;
static uint64_t g_cur = 0;
static bool g_init = false;

static void A031328_add_pos(uint64_t p)
{
    if (g_cnt == g_pcap) {
        size_t nc = g_pcap ? g_pcap * 2 : 1024;
        uint64_t *t = (uint64_t *)realloc(g_pos, nc * sizeof(uint64_t));
        if (!t) abort();
        g_pos = t;
        g_pcap = nc;
    }
    g_pos[g_cnt++] = p;
}

static void A031328_step(void)
{
    /* scan digits of x (most significant first) */
    for (size_t i = g_xl; i-- > 0; ) {
        g_cur++;
        if (g_x[i] == 3) A031328_add_pos(g_cur);
    }
    /* new x = y, new y = x + y */
    if (g_yl + 1 > g_cap) {
        size_t nc = g_cap * 2 + 16;
        uint8_t *a = (uint8_t *)realloc(g_x, nc);
        uint8_t *b = (uint8_t *)realloc(g_y, nc);
        if (!a || !b) abort();
        g_x = a;
        g_y = b;
        g_cap = nc;
    }
    size_t i;
    unsigned carry = 0;
    for (i = 0; i < g_yl; i++) {
        unsigned da = (i < g_xl) ? g_x[i] : 0;
        unsigned s = da + g_y[i] + carry;
        g_x[i] = (uint8_t)(s % 10);
        carry = s / 10;
    }
    if (carry) g_x[i++] = (uint8_t)carry;
    {
        uint8_t *t = g_x; g_x = g_y; g_y = t;
        g_xl = g_yl;
        g_yl = i;
    }
}

seq_t a(idx_t n)
{
    if (!g_init) {
        g_cap = 64;
        g_x = (uint8_t *)malloc(g_cap);
        g_y = (uint8_t *)malloc(g_cap);
        if (!g_x || !g_y) abort();
        g_x[0] = 1; g_xl = 1;
        g_y[0] = 2; g_yl = 1;
        g_init = true;
    }
    while (g_cnt < (size_t)n) A031328_step();
    return (seq_t)g_pos[n - 1];
}
