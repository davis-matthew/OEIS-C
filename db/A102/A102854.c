/*
 * A102854  Prime at which n appears for the first time in A102350.
 * https://oeis.org/A102854
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least prime p such that exactly n primes q < p have p mod
 *            q prime (A102350(p) = n); found by scanning primes and memoizing
 *            first appearances
 * Range:     u8 n <= 11, u16 n <= 430, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *g_pr = NULL;      /* primes found so far */
static size_t g_pn = 0, g_pcap = 0;
static unsigned char *g_isp = NULL; /* g_isp[x] = 1 if x prime, for x <= g_last */
static size_t g_ispcap = 0;
static uint64_t g_last = 1;         /* last number examined */
static uint64_t *g_first = NULL;    /* g_first[c] = least prime with count c, 0 unknown */
static size_t g_fcap = 0;

static void a102854_push_prime(uint32_t p)
{
    if (g_pn == g_pcap) {
        g_pcap = g_pcap ? g_pcap * 2 : 1024;
        g_pr = (uint32_t *)realloc(g_pr, g_pcap * sizeof(uint32_t));
        if (!g_pr) exit(1);
    }
    g_pr[g_pn++] = p;
}

static void a102854_step(void)
{
    /* examine next number, process it if prime */
    uint64_t m = g_last + 1;
    if (m >= g_ispcap) {
        size_t nc = g_ispcap ? g_ispcap * 2 : 4096;
        g_isp = (unsigned char *)realloc(g_isp, nc);
        if (!g_isp) exit(1);
        for (size_t i = g_ispcap; i < nc; i++) g_isp[i] = 0;
        g_ispcap = nc;
    }
    g_last = m;
    bool pr = m >= 2;
    for (size_t i = 0; i < g_pn && pr; i++) {
        uint64_t q = g_pr[i];
        if (q * q > m) break;
        if (m % q == 0) pr = false;
    }
    if (!pr) return;
    g_isp[m] = 1;
    size_t cnt = 0;
    for (size_t i = 0; i < g_pn; i++) {
        uint64_t r = m % g_pr[i];
        if (g_isp[r]) cnt++;
    }
    a102854_push_prime((uint32_t)m);
    if (cnt >= g_fcap) {
        size_t nc = g_fcap ? g_fcap : 64;
        while (nc <= cnt) nc *= 2;
        g_first = (uint64_t *)realloc(g_first, nc * sizeof(uint64_t));
        if (!g_first) exit(1);
        for (size_t i = g_fcap; i < nc; i++) g_first[i] = 0;
        g_fcap = nc;
    }
    if (g_first[cnt] == 0) g_first[cnt] = m;
}

seq_t a(idx_t n)
{
    while (n >= g_fcap || g_first[n] == 0)
        a102854_step();
    return (seq_t)g_first[n];
}
