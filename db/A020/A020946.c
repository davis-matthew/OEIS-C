/*
 * A020946  a(n) is the smallest number k such that A002487(k) = n.
 * https://oeis.org/A020946
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A002487(k) = n; search over fractions n/m
 *            (gcd(m,n)=1, 1<=m<=n) in the Calkin-Wilf tree, taking the
 *            shortest/lexicographically least path. a(0)=0, a(1)=1
 * Range:     u8 n <= 27, u16 n <= 875, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t A020946_gcd(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    uint64_t N = (uint64_t)n;
    /* path length is at most N-1 steps (sum of quotients - 1 <= N-1) */
    size_t cap = (size_t)N + 2;
    unsigned char *best = (unsigned char *)malloc(cap);
    unsigned char *cur = (unsigned char *)malloc(cap);
    size_t bestlen = (size_t)-1;
    for (uint64_t m = 1; m <= N; m++) {
        if (A020946_gcd(N, m) != 1) continue;
        uint64_t p = N, q = m;
        size_t len = 0;
        int ok = 1;
        while (!(p == 1 && q == 1)) {
            if (len >= bestlen) { ok = 0; break; }
            if (p > q) { cur[len++] = 1; p -= q; }
            else { cur[len++] = 0; q -= p; }
        }
        if (!ok) continue;
        int better = 0;
        if (len < bestlen) better = 1;
        else {
            for (size_t i = len; i-- > 0;) {
                if (cur[i] != best[i]) { better = (cur[i] < best[i]); break; }
            }
        }
        if (better) {
            unsigned char *t = best; best = cur; cur = t;
            bestlen = len;
        }
    }
    seq_t k = 1;
    for (size_t i = bestlen; i-- > 0;) {
        k = k * 2 + (seq_t)best[i];
    }
    free(best);
    free(cur);
    return k;
}
