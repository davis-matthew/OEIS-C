/*
 * A022298  Exactly half of first n terms of A006928 are 1's (not known to be
 *          infinite).
 * https://oeis.org/A022298
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th (offset 0) m>=1 such that exactly m/2 of the first m
 *            terms of A006928 equal 1; computed by generating the Kolakoski
 *            sequence and scanning
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A022298_build(idx_t need) {
    idx_t cap = need + 4, len, j;
    unsigned char *s;
    if (cap < 8) cap = 8;
    s = (unsigned char *)malloc((size_t)(cap + 1));
    s[0] = 0; s[1] = 1; s[2] = 2; s[3] = 2;
    len = 3; j = 3;
    while (len < need) {
        unsigned char v = (unsigned char)(3 - s[len]);
        unsigned char r = s[j];
        unsigned char t;
        for (t = 0; t < r && len < cap; t++) s[++len] = v;
        j++;
    }
    return s;
}

seq_t a(idx_t n) {
    idx_t L = 16 * (n + 1) + 64;
    for (;;) {
        unsigned char *s = A022298_build(L + 2);
        idx_t m, ones = 1, found = 0;
        for (m = 2; m < L; m++) {
            if (s[m + 1] == 1) ones++;
            if (2 * ones == m) {
                if (found == n) {
                    free(s);
                    return (seq_t)m;
                }
                found++;
            }
        }
        free(s);
        L *= 2;
    }
}
