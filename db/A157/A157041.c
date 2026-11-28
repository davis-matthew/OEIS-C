/*
 * A157041  Indices of 2's in A090822.
 * https://oeis.org/A157041
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th 2 in Gijswijt's sequence A090822
 *            (computed by generating A090822 with run-length counting per
 *            block length)
 * Range:     u8 n <= 132, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static unsigned char *g_s = NULL;   /* Gijswijt terms (0-based), values small */
static uint32_t *g_m = NULL;        /* g_m[k]: match-run length with lag k ending at last position */
static uint64_t g_len = 0;
static uint64_t g_cap = 0;
static uint32_t g_next = 1;         /* next term to append */
static uint64_t *g_twos = NULL;     /* 1-based indices of 2's */
static uint64_t g_ntw = 0, g_twcap = 0;

static void A157041_grow(void)
{
    uint64_t nc = g_cap ? g_cap * 2 : 1024;
    g_s = (unsigned char *)realloc(g_s, nc);
    g_m = (uint32_t *)realloc(g_m, nc * sizeof(uint32_t));
    memset(g_m + g_cap, 0, (nc - g_cap) * sizeof(uint32_t));
    g_cap = nc;
}

static void A157041_step(void)
{
    if (g_len + 1 >= g_cap) A157041_grow();
    uint64_t p = g_len;
    unsigned char v = (unsigned char)g_next;
    g_s[p] = v;
    uint32_t q = 0;
    for (uint64_t k = 1; k <= p; k++) {
        uint32_t m = (g_s[p - k] == v) ? g_m[k] + 1 : 0;
        g_m[k] = m;
        if (m >= (uint64_t)k * (q + 1)) q = (uint32_t)(m / k);
    }
    g_len = p + 1;
    g_next = q + 1;
    if (v == 2) {
        if (g_ntw >= g_twcap) {
            g_twcap = g_twcap ? g_twcap * 2 : 1024;
            g_twos = (uint64_t *)realloc(g_twos, g_twcap * sizeof(uint64_t));
        }
        g_twos[g_ntw++] = p + 1;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (g_len == 0) {
        A157041_grow();
        g_s[0] = 1;
        g_len = 1;
        g_next = 1;
    }
    while (g_ntw < (uint64_t)n) A157041_step();
    return (seq_t)g_twos[n - 1];
}
