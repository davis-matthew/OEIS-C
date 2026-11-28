/*
 * A334867  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A329697(i) = A329697(j) and A334204(i) = A334204(j) for all i,
 *          j >= 1.
 * https://oeis.org/A334867
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth transform of the pairs [A329697(n),
 *            A334204(n)]; computed by assigning ids in order of first
 *            appearance
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static uint64_t A329697_lpd(uint64_t m)
{
    uint64_t largest = 0;
    while ((m & 1ULL) == 0) {
        largest = 2;
        m >>= 1;
    }
    for (uint64_t f = 3; f <= m / f; f += 2) {
        if (m % f == 0) {
            largest = f;
            while (m % f == 0)
                m /= f;
        }
    }
    if (m > 1)
        largest = m;
    return largest;
}

static unsigned long long A329697_rec(uint64_t n)
{
    if (n <= 2)
        return 0;
    if ((n & (n - 1)) == 0)
        return 0;
    while ((n & 1) == 0)
        n >>= 1;
    uint64_t lpf = A329697_lpd(n);
    if (lpf == 0)
        lpf = n;
    uint64_t next = n - n / lpf;
    return 1 + A329697_rec(next);
}

static unsigned long long A334204_a(uint64_t n)
{
    uint64_t pr[64];
    uint32_t e[64];
    int i, j, np = 0;
    uint64_t c;
    for (c = 2; np < 64; c++) {
        bool ok = true;
        for (j = 0; j < np && pr[j] * pr[j] <= c; j++)
            if (c % pr[j] == 0) { ok = false; break; }
        if (ok) pr[np++] = c;
    }
    for (i = 0; i < 64; i++) e[i] = 0;
    if (n == 0) return 0;

    int r = 0;
    int prev = 0, bitpos = 1;
    uint64_t tmp = n;
    while (tmp) {
        if (tmp & 1) {
            e[r] += (uint32_t)(bitpos - prev - 1);
            prev = bitpos;
            r++;
        }
        bitpos++;
        tmp >>= 1;
    }
    e[r - 1] += 1;

    unsigned long long count = 0;
    for (;;) {
        int top = -1;
        for (i = 63; i >= 0; i--)
            if (e[i]) { top = i; break; }
        if (top <= 0) break;
        e[top]--;
        uint64_t m = pr[top] - 1;
        for (j = 0; j < top && m > 1; j++) {
            while (m % pr[j] == 0) { m /= pr[j]; e[j]++; }
        }
        count++;
    }
    return count;
}

static unsigned long long *g_ids = NULL;
static unsigned long long *g_pa = NULL;
static unsigned long long *g_pb = NULL;
static size_t g_n = 0, g_cap = 0, g_np = 0, g_pcap = 0;

seq_t a(idx_t n)
{
    while (g_n < (size_t)n) {
        size_t k = g_n + 1;
        unsigned long long x = A329697_rec((uint64_t)k);
        unsigned long long y = A334204_a((uint64_t)k);
        size_t q;
        unsigned long long id = 0;
        for (q = 0; q < g_np; q++)
            if (g_pa[q] == x && g_pb[q] == y) { id = q + 1; break; }
        if (!id) {
            if (g_np == g_pcap) {
                g_pcap = g_pcap ? g_pcap * 2 : 256;
                g_pa = (unsigned long long *)realloc(g_pa, g_pcap * sizeof(unsigned long long));
                g_pb = (unsigned long long *)realloc(g_pb, g_pcap * sizeof(unsigned long long));
            }
            g_pa[g_np] = x;
            g_pb[g_np] = y;
            g_np++;
            id = g_np;
        }
        if (g_n == g_cap) {
            g_cap = g_cap ? g_cap * 2 : 1024;
            g_ids = (unsigned long long *)realloc(g_ids, g_cap * sizeof(unsigned long long));
        }
        g_ids[g_n++] = id;
    }
    return (seq_t)g_ids[(size_t)n - 1];
}
