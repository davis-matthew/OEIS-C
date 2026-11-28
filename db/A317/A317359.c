/*
 * A317359  a(0) = 0, a(1) = 1; for n >= 2, a(n) = freq(a(n-g(n)),n) where g =
 *          A000523 and freq(i, j) is the number of times i appears in the
 *          terms a(0) .. a(j-1).
 * https://oeis.org/A317359
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = freq(a(n-g(n)),n) with g(n)=floor(log_2(n)) (A000523),
 *            a(0)=0, a(1)=1; computed iteratively with memoized terms and a
 *            frequency table
 * Range:     u8 n <= 1663, u16 n <= 65536, u32 n <= 65536, u64 n <= 65536,
 *            u128 n <= 65536, big any n
 * Validated: full, pass, 65537 terms through n = 65536 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t *A317359_terms = 0;
static idx_t *A317359_cnt = 0;
static idx_t A317359_len = 0;
static idx_t A317359_cap = 0;

static unsigned A317359_g(idx_t n) {
    unsigned r = 0;
    while (n > 1) { n >>= 1; r++; }
    return r;
}

seq_t a(idx_t n) {
    if (n < 2) return (seq_t)n;
    if (n >= A317359_cap) {
        idx_t nc = A317359_cap * 2;
        if (nc < n + 1) nc = n + 1;
        if (nc < 64) nc = 64;
        A317359_terms = (idx_t *)realloc(A317359_terms, (size_t)nc * sizeof(idx_t));
        A317359_cnt = (idx_t *)realloc(A317359_cnt, (size_t)nc * sizeof(idx_t));
        for (idx_t i = A317359_cap; i < nc; i++) {
            A317359_terms[i] = 0;
            A317359_cnt[i] = 0;
        }
        A317359_cap = nc;
    }
    if (A317359_len < 2) {
        A317359_terms[0] = 0;
        A317359_terms[1] = 1;
        A317359_cnt[0] = 1;
        A317359_cnt[1] = 1;
        A317359_len = 2;
    }
    for (idx_t m = A317359_len; m <= n; m++) {
        idx_t v = A317359_terms[m - A317359_g(m)];
        idx_t t = A317359_cnt[v];
        A317359_terms[m] = t;
        A317359_cnt[t]++;
    }
    if (n >= A317359_len) A317359_len = n + 1;
    return (seq_t)A317359_terms[n];
}
