/*
 * A258437  Smallest number m such that A062234(m) = A062234(m-1+k) for k =
 *          1..n.
 * https://oeis.org/A258437
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = A062234 index where the first maximal run of exactly n
 *            equal consecutive terms of A062234(k) = 2*prime(k) - prime(k+1)
 *            starts; found by a segmented odd-only sieve of Eratosthenes that
 *            streams the primes in order
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define A258437_SEG (1u << 16)
#define A258437_B 131072u
#define A258437_P 15015u

static uint64_t a258437_memo[64];

static uint64_t a258437_search(uint64_t n)
{
    size_t seg_n = A258437_SEG;
    size_t pat_n = A258437_P + seg_n;
    size_t cap = A258437_B / 2 + 16;
    uint8_t *pat = (uint8_t *)malloc(pat_n);
    uint8_t *seg = (uint8_t *)malloc(seg_n);
    uint8_t *bc = (uint8_t *)calloc(A258437_B + 1, 1);
    uint32_t *bp = (uint32_t *)malloc(sizeof(uint32_t) * cap);
    uint64_t *off = (uint64_t *)malloc(sizeof(uint64_t) * cap);
    if (!pat || !seg || !bc || !bp || !off) abort();
    size_t nb = 0, i;
    uint32_t x, y;

    for (x = 2; (uint64_t)x * x <= A258437_B; x++)
        if (!bc[x])
            for (y = x * x; y <= A258437_B; y += x) bc[y] = 1;
    for (x = 17; x <= A258437_B; x += 2)
        if (!bc[x] && nb < cap) {
            bp[nb] = x;
            off[nb] = ((uint64_t)x * x - 1) / 2;
            nb++;
        }
    for (i = 0; i < pat_n; i++) {
        uint64_t v = 2 * (uint64_t)i + 1;
        pat[i] = (uint8_t)(v % 3 == 0 || v % 5 == 0 || v % 7 == 0 || v % 11 == 0 || v % 13 == 0);
    }

    int have_prev = 0, have_run = 0;
    int64_t pprev = 0, cur = 0;
    uint64_t k = 0, len = 0, start = 0, result = 0;
    int done = 0;
    uint64_t lo = 0;
    const uint64_t maxnum = (uint64_t)A258437_B * A258437_B;

    while (!done) {
        uint64_t hi_num = 2 * (lo + seg_n) + 1;
        if (hi_num > maxnum) break;
        memcpy(seg, pat + (size_t)(lo % A258437_P), seg_n);
        if (lo == 0) {
            seg[0] = 1;
            seg[1] = seg[2] = seg[3] = seg[5] = seg[6] = 0;
        }
        for (size_t j = 0; j < nb; j++) {
            uint64_t p = bp[j];
            uint64_t o = off[j];
            if (o >= seg_n) { off[j] = o - seg_n; continue; }
            size_t q = (size_t)o;
            for (; q < seg_n; q += (size_t)p) seg[q] = 1;
            off[j] = q - seg_n;
        }
        for (i = 0; i < seg_n && !done; i++) {
            if (seg[i]) continue;
            int64_t p = (int64_t)(2 * (lo + i) + 1);
            if (!have_prev) {
                pprev = 2;
                k = 1;
                have_prev = 1;
            }
            int64_t v = 2 * pprev - p;
            if (!have_run) {
                cur = v; len = 1; start = k; have_run = 1;
            } else if (v == cur) {
                len++;
            } else {
                if (len == n) { result = start; done = 1; }
                cur = v; len = 1; start = k;
            }
            pprev = p;
            k++;
        }
        lo += seg_n;
    }
    free(pat); free(seg); free(bc); free(bp); free(off);
    return result;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n < 64) {
        if (!a258437_memo[n]) a258437_memo[n] = a258437_search((uint64_t)n);
        return (seq_t)a258437_memo[n];
    }
    return (seq_t)a258437_search((uint64_t)n);
}
