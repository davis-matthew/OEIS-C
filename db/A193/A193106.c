/*
 * A193106  Minimal number of terms of A005826 needed to sum to n.
 * https://oeis.org/A193106
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min number of terms t_k = k*(k+1)*(k+5)/6 - 1 (k >= 1; 1,
 *            6, 15, 29, 49, ...) summing to n-1, with a(1) = 1. Computed by a
 *            coin-change dynamic program (unbounded knapsack) over all values
 *            up to n-1
 * Range:     u8 n <= 121, u16 n <= 121, u32 n <= 121, u64 n <= 121,
 *            u128 n <= 121, big any n
 * Validated: partial, pass, 121 terms through n = 121 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static unsigned char *A193106_tab = NULL;
static size_t A193106_len = 0;

static size_t A193106_term(size_t k) {
    return k * (k + 1) * (k + 5) / 6 - 1;
}

static void A193106_build(size_t size) {
    unsigned char *t = (unsigned char *)malloc(size + 1);
    size_t i, k;
    if (!t) abort();
    t[0] = 0;
    for (i = 1; i <= size; i++) {
        unsigned char best = 255;
        for (k = 1; ; k++) {
            size_t s = A193106_term(k);
            unsigned char v;
            if (s > i) break;
            v = (unsigned char)(t[i - s] + 1);
            if (v < best) best = v;
        }
        t[i] = best;
    }
    free(A193106_tab);
    A193106_tab = t;
    A193106_len = size + 1;
}

seq_t a(idx_t n) {
    size_t m;
    if (n <= 1) return (seq_t)1;
    m = (size_t)(n - 1);
    if (m >= A193106_len) {
        size_t sz = m * 2;
        if (sz < 1024) sz = 1024;
        A193106_build(sz);
    }
    return (seq_t)A193106_tab[m];
}
