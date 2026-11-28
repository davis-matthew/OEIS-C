/*
 * A116627  a(n) = First integer i such that A116626(i) = n, 0 if n never
 *          occurs in A116626.
 * https://oeis.org/A116627
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least i with A116626(i) = n (0 if none); found by
 *            generating A116626 (a(1)=1; even k: least i>1 with i and i XOR
 *            a(k-1) both unused, a(k) = i XOR a(k-1); odd k: a(k) = a(k-1)
 *            XOR a(k-2)) until n appears
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

static uint64_t *g_vals = NULL;     /* A116626 terms, 0-based */
static size_t g_len = 0, g_cap = 0;
static uint32_t *g_pos = NULL;      /* g_pos[v] = 1-based first index of v, 0 if absent */
static size_t g_pcap = 0;
static uint64_t g_lo = 2;           /* every value in [2, g_lo) is already used */

static void g_ensure_pos(uint64_t v)
{
    if (v < g_pcap) return;
    size_t nc = g_pcap ? g_pcap : 1024;
    while (nc <= v) nc *= 2;
    uint32_t *p = (uint32_t *)realloc(g_pos, nc * sizeof(uint32_t));
    if (!p) exit(EXIT_FAILURE);
    memset(p + g_pcap, 0, (nc - g_pcap) * sizeof(uint32_t));
    g_pos = p;
    g_pcap = nc;
}

static bool g_has(uint64_t v)
{
    return v < g_pcap && g_pos[v] != 0;
}

static void g_extend(void)
{
    size_t k = g_len + 1;
    uint64_t val;
    if (k == 1) {
        val = 1;
    } else if (k % 2 == 1) {
        val = g_vals[g_len - 1] ^ g_vals[g_len - 2];
    } else {
        uint64_t prev = g_vals[g_len - 1];
        while (g_has(g_lo)) g_lo++;
        uint64_t i = g_lo;
        for (;;) {
            if (!g_has(i)) {
                uint64_t x = i ^ prev;
                if (!g_has(x)) { val = x; break; }
            }
            i++;
        }
    }
    if (g_len >= g_cap) {
        size_t nc = g_cap ? g_cap * 2 : 256;
        uint64_t *p = (uint64_t *)realloc(g_vals, nc * sizeof(uint64_t));
        if (!p) exit(EXIT_FAILURE);
        g_vals = p;
        g_cap = nc;
    }
    g_vals[g_len] = val;
    g_ensure_pos(val);
    if (g_pos[val] == 0) g_pos[val] = (uint32_t)(g_len + 1);
    g_len++;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    const size_t LIMIT = 2000000;
    uint64_t t = (uint64_t)n;
    while (!g_has(t)) {
        if (g_len >= LIMIT) return 0;
        g_extend();
    }
    return (seq_t)g_pos[t];
}
