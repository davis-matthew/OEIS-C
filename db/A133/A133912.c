/*
 * A133912  First differences of A007001.
 * https://oeis.org/A133912
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A007001(n) - A007001(n-1), with A007001(0) = 0 (so a(1) =
 *            1); A007001 is the fixed point of the morphism k -> 1,2,...,k+1
 *            starting from 1
 * Range:     i8 n <= 105, i16 n <= 105, i32 n <= 105, i64 n <= 105,
 *            i128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static unsigned int A007001_get(idx_t n) {
    static unsigned int *s = NULL;
    static idx_t len = 0;
    static idx_t cap = 0;
    static idx_t next = 1;

    if (n == 0) return 0;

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

    return s[n];
}

seq_t a(idx_t n) {
    unsigned int hi = A007001_get(n);
    unsigned int lo = A007001_get(n - 1);
    return (seq_t)hi - (seq_t)lo;
}
