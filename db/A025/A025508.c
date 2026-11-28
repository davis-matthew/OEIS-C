/*
 * A025508  Least k>1 such that first n terms of A006928 repeat beginning at
 *          k-th term.
 * https://oeis.org/A025508
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>1 such that A006928(k..k+n-1) = A006928(1..n);
 *            computed by Z-function search on the Kolakoski sequence
 * Range:     u8 n <= 17, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A025508_gen(uint64_t need) {
    uint64_t cap = need + 8, len = 3, j = 3, t;
    unsigned char *s = (unsigned char *)malloc((size_t)(cap + 1));
    s[0] = 0; s[1] = 1; s[2] = 2; s[3] = 2;
    while (len < need) {
        unsigned char v = (unsigned char)(3 - s[len]);
        unsigned char r = s[j];
        for (t = 0; t < r && len < cap; t++) s[++len] = v;
        j++;
    }
    return s;
}

seq_t a(idx_t n) {
    uint64_t L = 1024, N = (uint64_t)n;
    if (L < 4 * N) L = 4 * N;
    for (;;) {
        unsigned char *K = A025508_gen(L + 2);
        unsigned char *b = (unsigned char *)malloc((size_t)L);
        uint32_t *z = (uint32_t *)malloc((size_t)L * sizeof(uint32_t));
        uint64_t i, l = 0, r = 0, res = 0;
        for (i = 0; i < L; i++) b[i] = (i == 0) ? 1 : K[i + 2];
        z[0] = (uint32_t)L;
        for (i = 1; i < L; i++) {
            uint64_t k = 0;
            if (i < r) {
                k = z[i - l];
                if (k > r - i) k = r - i;
            }
            while (i + k < L && b[k] == b[i + k]) k++;
            z[i] = (uint32_t)k;
            if (i + k > r) { l = i; r = i + k; }
            if (k >= N) { res = i + 1; break; }
        }
        free(K); free(b); free(z);
        if (res) return (seq_t)res;
        L *= 4;
    }
}
