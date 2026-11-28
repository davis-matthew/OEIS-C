/*
 * A022297  Index of n-th 1 in A006928.
 * https://oeis.org/A022297
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n) = A013947(n) - 1 for n > 1, where A013947(n) is
 *            the position of the n-th 1 in the Kolakoski sequence A000002
 *            (1,2,2,1,1,2,1,2,2,...). Computed by generating the Kolakoski
 *            sequence
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    size_t L, len, j, i, ones;
    unsigned char *s;
    if (n <= 1) return (seq_t)1;
    L = (size_t)n * 3 + 24;
    s = (unsigned char *)malloc(L + 8);
    if (!s) return (seq_t)0;
    s[0] = 0; s[1] = 1; s[2] = 2; s[3] = 2;
    len = 3; j = 3;
    while (len < L) {
        unsigned char v = (unsigned char)(3 - s[len]);
        unsigned char r = s[j];
        unsigned char t;
        for (t = 0; t < r; t++) s[++len] = v;
        j++;
    }
    ones = 0;
    for (i = 1; i <= len; i++) {
        if (s[i] == 1) {
            ones++;
            if (ones == (size_t)n) {
                free(s);
                return (seq_t)(i - 1);
            }
        }
    }
    free(s);
    return (seq_t)0;
}
