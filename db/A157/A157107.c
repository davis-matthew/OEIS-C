/*
 * A157107  Indices of 4's in A090822.
 * https://oeis.org/A157107
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th 4 in Gijswijt's sequence A090822
 *            (computed by generating A090822 with run-length counters per
 *            period p)
 * Range:     u8 n <= 1, u16 n <= 300, u32 n <= 300, u64 n <= 300,
 *            u128 n <= 300, big any n
 * Validated: full, pass, 300 terms through n = 300 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned char *g_seq = NULL;   /* g_seq[i] = A090822(i+1) */
static uint32_t *g_m = NULL;          /* g_m[p]: trailing matches seq[i]==seq[i-p] */
static idx_t g_len = 0, g_cap = 0;
static idx_t *g_pos = NULL;           /* 1-based indices of 4's */
static idx_t g_cnt = 0, g_pcap = 0;

static void gij_reserve(idx_t need)
{
    if (g_cap >= need) return;
    idx_t nc = g_cap ? g_cap : 1024;
    while (nc < need) nc <<= 1;
    g_seq = (unsigned char *)realloc(g_seq, (size_t)nc);
    g_m = (uint32_t *)realloc(g_m, sizeof(uint32_t) * (size_t)(nc / 2 + 2));
    g_cap = nc;
}

static void gij_step(void)
{
    if (g_len == 0) {
        gij_reserve(2);
        g_seq[0] = 1;
        g_len = 1;
        if (g_pcap == 0) {
            g_pcap = 16;
            g_pos = (idx_t *)malloc(sizeof(idx_t) * (size_t)g_pcap);
        }
        return;
    }
    gij_reserve(g_len + 2);
    idx_t L = g_len;
    idx_t P = L / 2;
    if (P >= 1 && (L % 2 == 0)) {
        /* initialize new period p = P by scanning */
        idx_t p = P;
        uint32_t k = 0;
        idx_t i = L;
        while (i > p && g_seq[i - 1] == g_seq[i - 1 - p]) { k++; i--; }
        g_m[p] = k;
    }
    unsigned best = 1;
    for (idx_t p = 1; p <= P; ++p) {
        uint32_t mp = g_m[p];
        if (mp >= p) {
            unsigned c = (unsigned)(mp / p) + 1;
            if (c > best) best = c;
        }
    }
    unsigned char v = (unsigned char)best;
    g_seq[L] = v;
    for (idx_t p = 1; p <= P; ++p) {
        g_m[p] = (g_seq[L - p] == v) ? g_m[p] + 1 : 0;
    }
    g_len = L + 1;
    if (v == 4) {
        if (g_cnt == g_pcap) {
            g_pcap *= 2;
            g_pos = (idx_t *)realloc(g_pos, sizeof(idx_t) * (size_t)g_pcap);
        }
        g_pos[g_cnt++] = g_len;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (g_cnt < n) gij_step();
    return (seq_t)g_pos[n - 1];
}
