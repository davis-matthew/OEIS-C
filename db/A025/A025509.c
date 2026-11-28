/*
 * A025509  Least k>1 such that reverse of first n terms of A006928 repeats
 *          beginning at k-th term.
 * https://oeis.org/A025509
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) = least k>1 such that A006928(k+j) = A006928(n-j)
 *            for j = 0..n-1, using the Kolakoski sequence generated on the
 *            fly with a doubling buffer
 * Range:     u8 n <= 24, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *kol_gen(idx_t need) {
    idx_t cap = need + 8, len = 3, j = 3;
    unsigned char *s = (unsigned char *)malloc((size_t)(cap + 2));
    s[0] = 0; s[1] = 1; s[2] = 2; s[3] = 2;
    while (len < need) {
        unsigned char v = (unsigned char)(3 - s[len]);
        unsigned char r = s[j];
        unsigned char t;
        for (t = 0; t < r && len < cap; t++) s[++len] = v;
        j++;
    }
    return s;
}

/* A006928(i) = 1 if i==1 else Kolakoski(i+1) */
static unsigned char kt(const unsigned char *s, idx_t i) {
    return i == 1 ? 1 : s[i + 1];
}

seq_t a(idx_t n) {
    idx_t M = 4096;
    if (M < 4 * n) M = 4 * n;
    for (;;) {
        unsigned char *s = kol_gen(M + 2);
        idx_t k, j;
        for (k = 2; k + n - 1 <= M; k++) {
            int ok = 1;
            for (j = 0; j < n; j++) {
                if (kt(s, k + j) != kt(s, n - j)) { ok = 0; break; }
            }
            if (ok) { free(s); return (seq_t)k; }
        }
        free(s);
        M *= 2;
    }
}
