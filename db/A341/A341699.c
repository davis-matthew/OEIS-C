/*
 * A341699  a(n) is the least m such that A341694(m, k) = n for some k > 0.
 * https://oeis.org/A341699
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = least m such that A341694(m,k) = n for some k > 0;
 *            computed by scanning rows m = 1, 2, ... in order (rows grow, so
 *            each is cut off once its terms pass the cap) and caching the
 *            first row where each value occurs
 * Range:     u8 n <= 118, u16 n <= 1931, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A341699_CAP 20000
#define A341699_BUF 65536

static unsigned long long A341699_buf[A341699_BUF];

/* Emit values <= cap of row m of A341694 into out; returns count. */
static size_t A341699_row(uint64_t m, unsigned long long cap, unsigned long long *out)
{
    unsigned long long runs[70];
    int r = 0;
    uint64_t x = m;
    unsigned long long L = 0;
    size_t cnt = 0;
    while (x) {
        uint64_t bit = x & 1;
        unsigned long long c = 0;
        while (x && (x & 1) == bit) { c++; x >>= 1; }
        runs[r++] = c;
        L += c;
    }
    if (r == 1) {
        if (L <= cap) out[cnt++] = L;
        return cnt;
    }
    unsigned long long window = 0;
    size_t i;
    for (i = 1; i < A341699_BUF; i++) {
        unsigned long long v;
        if ((int)i <= r) v = runs[i - 1];
        else v = window;
        A341699_buf[i] = v;
        window += v;
        if ((long long)i - r >= 1) window -= A341699_buf[i - r];
        if (v <= cap) out[cnt++] = v;
        else if ((int)i > r) break;
        if (cnt >= A341699_BUF - 2) break;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    static uint64_t best[A341699_CAP + 1];
    static uint64_t next_m = 1;
    static unsigned long long vals[A341699_BUF];

    if (n <= (idx_t)A341699_CAP) {
        while (best[n] == 0) {
            size_t c = A341699_row(next_m, A341699_CAP, vals);
            for (size_t j = 0; j < c; j++) {
                unsigned long long v = vals[j];
                if (v >= 1 && v <= A341699_CAP && best[v] == 0) best[v] = next_m;
            }
            next_m++;
        }
        return (seq_t)best[n];
    }
    /* large n: direct scan */
    for (uint64_t m = 1;; m++) {
        size_t c = A341699_row(m, (unsigned long long)n, vals);
        for (size_t j = 0; j < c; j++)
            if (vals[j] == (unsigned long long)n) return (seq_t)m;
    }
}
