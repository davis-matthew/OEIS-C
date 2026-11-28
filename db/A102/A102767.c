/*
 * A102767  Gap length between consecutive primes in A064413.
 * https://oeis.org/A102767
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = j-i-1 where prime(n)=A064413(i), prime(n+1)=A064413(j);
 *            computed by simulating the EKG sequence (search)
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static unsigned char *g_used = NULL;
static uint64_t *g_nxt = NULL;
static uint64_t g_cap = 0;
static uint64_t g_cur = 0, g_pos = 0;
static uint64_t *g_ppos = NULL;
static uint64_t g_pcnt = 0, g_pcap = 0;

static void A102767_ensure(uint64_t c)
{
    if (c < g_cap) return;
    uint64_t nc = g_cap ? g_cap : 1024;
    while (nc <= c) nc *= 2;
    g_used = (unsigned char *)realloc(g_used, nc);
    g_nxt = (uint64_t *)realloc(g_nxt, nc * sizeof(uint64_t));
    if (!g_used || !g_nxt) exit(1);
    memset(g_used + g_cap, 0, nc - g_cap);
    memset(g_nxt + g_cap, 0, (nc - g_cap) * sizeof(uint64_t));
    g_cap = nc;
}

static bool A102767_isprime(uint64_t x)
{
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

static void A102767_record(uint64_t t, uint64_t pos)
{
    if (!A102767_isprime(t)) return;
    if (g_pcnt == g_pcap) {
        g_pcap = g_pcap ? g_pcap * 2 : 64;
        g_ppos = (uint64_t *)realloc(g_ppos, g_pcap * sizeof(uint64_t));
        if (!g_ppos) exit(1);
    }
    g_ppos[g_pcnt++] = pos;
}

static void A102767_step(void)
{
    uint64_t x = g_cur, best = 0;
    uint64_t y = x;
    for (uint64_t p = 2; p * p <= y || y > 1; p++) {
        if (p * p > y) p = y;
        if (y % p) continue;
        while (y % p == 0) y /= p;
        A102767_ensure(p);
        uint64_t c = g_nxt[p] ? g_nxt[p] : p;
        for (;;) {
            A102767_ensure(c);
            if (!g_used[c]) break;
            c += p;
        }
        g_nxt[p] = c;
        if (!best || c < best) best = c;
        if (y == 1) break;
    }
    A102767_ensure(best);
    g_used[best] = 1;
    g_cur = best;
    g_pos++;
    A102767_record(best, g_pos);
}

seq_t a(idx_t n)
{
    if (g_cap == 0) {
        A102767_ensure(1024);
        g_used[1] = g_used[2] = 1;
        g_cur = 2;
        g_pos = 2;
        A102767_record(2, 2);
    }
    while (g_pcnt < (uint64_t)n + 1) A102767_step();
    return (seq_t)(g_ppos[n] - g_ppos[n - 1] - 1);
}
