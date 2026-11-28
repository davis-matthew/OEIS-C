/*
 * A387640  A387523(n) is the a(n)-th prime number.
 * https://oeis.org/A387640
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000720(A387523(n)); A387523 is found by simulating
 *            A386482, then pi is counted with a sieve
 * Range:     u8 n <= 255, u16 n <= 10949, u32 n <= 10949, u64 n <= 10949,
 *            u128 n <= 10949, big any n
 * Validated: full, pass, 10949 terms through n = 10949 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static uint8_t *g_used = NULL;
static uint8_t *g_seen = NULL;
static size_t g_cap = 0;
static uint64_t *g_primes = NULL;
static size_t g_pcnt = 0, g_pcap = 0;
static uint64_t g_prev = 0;

static void A387523_ensure(size_t need)
{
    if (need < g_cap) return;
    size_t nc = g_cap ? g_cap : 1024;
    while (nc <= need) nc <<= 1;
    uint8_t *u = (uint8_t *)realloc(g_used, nc);
    if (!u) abort();
    g_used = u;
    uint8_t *s = (uint8_t *)realloc(g_seen, nc);
    if (!s) abort();
    g_seen = s;
    memset(g_used + g_cap, 0, nc - g_cap);
    memset(g_seen + g_cap, 0, nc - g_cap);
    g_cap = nc;
}

static size_t A387523_factor(uint64_t x, uint64_t *ps)
{
    size_t c = 0;
    for (uint64_t d = 2; d * d <= x; d++) {
        if (x % d == 0) {
            ps[c++] = d;
            while (x % d == 0) x /= d;
        }
    }
    if (x > 1) ps[c++] = x;
    return c;
}

static void A387523_note(uint64_t t)
{
    uint64_t ps[24];
    size_t c = A387523_factor(t, ps);
    for (size_t i = 0; i < c; i++) {
        A387523_ensure((size_t)ps[i]);
        if (!g_seen[ps[i]]) {
            g_seen[ps[i]] = 1;
            if (g_pcnt == g_pcap) {
                g_pcap = g_pcap ? g_pcap * 2 : 64;
                g_primes = (uint64_t *)realloc(g_primes, g_pcap * sizeof(uint64_t));
                if (!g_primes) abort();
            }
            g_primes[g_pcnt++] = ps[i];
        }
    }
}

static void A387523_step(void)
{
    uint64_t prev = g_prev;
    uint64_t ps[24];
    size_t c = A387523_factor(prev, ps);
    uint64_t best = 0;
    for (size_t i = 0; i < c; i++) {
        uint64_t p = ps[i];
        uint64_t m = ((prev - 1) / p) * p;
        while (m >= p && g_used[m]) m -= p;
        if (m >= p && m > best) best = m;
    }
    if (!best) {
        for (size_t i = 0; i < c; i++) {
            uint64_t p = ps[i];
            uint64_t m = (prev / p + 1) * p;
            A387523_ensure((size_t)m);
            while (g_used[m]) {
                m += p;
                A387523_ensure((size_t)m);
            }
            if (!best || m < best) best = m;
        }
    }
    A387523_ensure((size_t)best);
    g_used[best] = 1;
    g_prev = best;
    A387523_note(best);
}

static uint64_t A387523_pi(uint64_t n)
{
    if (n < 2) return 0;
    uint8_t *s = (uint8_t *)malloc((size_t)n + 1);
    if (!s) abort();
    memset(s, 1, (size_t)n + 1);
    for (uint64_t i = 2; i * i <= n; i++) {
        if (s[i]) {
            for (uint64_t j = i * i; j <= n; j += i) s[j] = 0;
        }
    }
    uint64_t cnt = 0;
    for (uint64_t i = 2; i <= n; i++) cnt += s[i];
    free(s);
    return cnt;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!g_used) {
        A387523_ensure(1024);
        g_used[1] = 1;
        g_used[2] = 1;
        g_prev = 2;
        A387523_note(2);
    }
    while (g_pcnt < (size_t)n) A387523_step();
    return (seq_t)A387523_pi(g_primes[(size_t)n - 1]);
}
