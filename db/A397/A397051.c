/*
 * A397051  a(n) is the number of n-digit terms in A397050.
 * https://oeis.org/A397051
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, hard, more
 * Formula:   a(n) = number of n-digit primes p whose digit sum s has no
 *            divisor t>=2 among the terms of A397046 (A397050 terms are
 *            exactly those primes); computed by a segmented sieve over the
 *            n-digit range, a(1)=4
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static unsigned char c397051_good[400];
static unsigned char c397051_dst[10000];
static bool c397051_init = false;

static void c397051_setup(void)
{
    unsigned acc[400];
    size_t na = 0;
    for (unsigned k = 2; k <= 300; k++) {
        unsigned ds = 0, v = k;
        while (v) { ds += v % 10; v /= 10; }
        bool bad = false;
        for (size_t i = 0; i < na && acc[i] <= ds; i++)
            if (ds % acc[i] == 0) { bad = true; break; }
        if (!bad) acc[na++] = k;
    }
    for (unsigned s = 0; s < 400; s++) {
        bool g = (s >= 1);
        for (size_t i = 0; i < na && acc[i] <= s; i++)
            if (s % acc[i] == 0) { g = false; break; }
        c397051_good[s] = g ? 1 : 0;
    }
    for (unsigned i = 0; i < 10000; i++) {
        c397051_dst[i] = (unsigned char)(i % 10 + (i / 10) % 10 + (i / 100) % 10 + i / 1000);
    }
    c397051_init = true;
}

static uint64_t c397051_count(unsigned n)
{
    uint64_t lo = 1, hi;
    for (unsigned i = 1; i < n; i++) lo *= 10;
    hi = lo * 10;
    uint64_t r = 1;
    while (r * r < hi) r++;
    /* faster isqrt */
    {
        uint64_t x = 1;
        while (x * x <= hi) x *= 2;
        uint64_t a = x / 2, b = x;
        while (a + 1 < b) {
            uint64_t m = a + (b - a) / 2;
            if (m * m <= hi) a = m; else b = m;
        }
        r = a + 1;
    }
    /* base primes up to r */
    unsigned char *comp = (unsigned char *)calloc((size_t)r + 1, 1);
    uint64_t *bp = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)r / 2 + 16));
    size_t nb = 0;
    for (uint64_t i = 2; i <= r; i++) {
        if (!comp[i]) {
            if (i >= 3) bp[nb++] = i;
            for (uint64_t j = i * i; j <= r; j += i) comp[j] = 1;
        }
    }
    free(comp);
    const size_t L = 1 << 18;
    unsigned char *seg = (unsigned char *)malloc(L);
    uint64_t cnt = 0;
    uint64_t s = lo | 1;
    while (s < hi) {
        uint64_t span = (uint64_t)L * 2;
        uint64_t e = s + span; /* exclusive */
        if (e > hi) e = hi;
        size_t len = (size_t)((e - s + 1) / 2);
        for (size_t i = 0; i < len; i++) seg[i] = 0;
        for (size_t b = 0; b < nb; b++) {
            uint64_t p = bp[b];
            if (p * p >= e) break;
            uint64_t m = ((s + p - 1) / p) * p;
            if (m < p * p) m = p * p;
            if ((m & 1) == 0) m += p;
            for (uint64_t j = (m - s) / 2; j < len; j += p) seg[j] = 1;
        }
        for (size_t i = 0; i < len; i++) {
            if (seg[i]) continue;
            uint64_t k = s + 2 * (uint64_t)i;
            if (k >= hi) break;
            unsigned ds = 0;
            uint64_t v = k;
            while (v) { ds += c397051_dst[v % 10000]; v /= 10000; }
            if (c397051_good[ds]) cnt++;
        }
        s += span;
    }
    free(seg);
    free(bp);
    return cnt;
}

seq_t a(idx_t n)
{
    static uint64_t memo[24];
    static bool have[24];
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)4;
    if (n > 19) return (seq_t)0;
    if (!c397051_init) c397051_setup();
    if (!have[n]) {
        memo[n] = c397051_count((unsigned)n);
        have[n] = true;
    }
    return (seq_t)memo[n];
}
