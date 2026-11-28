/*
 * A133913  Array read by ascending antidiagonals generated from partial sums
 *          of A007001.
 * https://oeis.org/A133913
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = r-th row partial-sum iteration of A007001: T(1,c) =
 *            A007001(c), T(r,c) = Sum_{j=1..c} T(r-1,j); a(n) reads T by
 *            ascending antidiagonals, a(d(d-1)/2 + k) = T(d-k+1, k)
 * Range:     u8 n <= 59, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A007001_a(idx_t n) {
    static unsigned int *s = NULL;
    static idx_t len = 0;
    static idx_t cap = 0;
    static idx_t next = 1;

    if (s == NULL) {
        cap = 64;
        s = (unsigned int *)malloc((size_t)(cap + 1) * sizeof(unsigned int));
        s[1] = 1;
        len = 0;
        next = 1;
    }

    while (len < n) {
        unsigned int k = s[next];
        idx_t need = len + (idx_t)k + 1;
        if (need > cap) {
            idx_t nc = cap * 2;
            while (nc < need) nc *= 2;
            s = (unsigned int *)realloc(s, (size_t)(nc + 1) * sizeof(unsigned int));
            cap = nc;
        }
        for (unsigned int j = 1; j <= k + 1; j++) {
            s[++len] = j;
        }
        next++;
    }

    return (seq_t)s[n];
}

seq_t a(idx_t n) {
    idx_t d = 1;
    while ((d * (d + 1)) / 2 < n) d++;
    idx_t k = n - (d * (d - 1)) / 2;
    idx_t r = d - k + 1;
    idx_t c = k;

    seq_t *buf = mem_new(seq_t, (size_t)c);
    for (idx_t j = 0; j < c; j++) buf[j] = A007001_a(j + 1);
    for (idx_t t = 1; t < r; t++) {
        for (idx_t j = 1; j < c; j++) buf[j] = buf[j] + buf[j - 1];
    }
    seq_t res = buf[c - 1];
    mem_free(buf);
    return res;
}
