/*
 * A329362  Length of the co-Lyndon factorization of the first n terms of
 *          A000002.
 * https://oeis.org/A329362
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of factors in the co-Lyndon factorization of the
 *            first n terms of the Kolakoski sequence A000002 (Duval's
 *            algorithm with the alphabet order reversed, 2<1)
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t len, r, i, j, k;
    unsigned char *s;
    unsigned long long cnt = 0;
    if (N == 0) return (seq_t)0;
    s = (unsigned char *)malloc(N + 8);
    if (!s) return (seq_t)0;
    s[0] = 1; s[1] = 2; s[2] = 2;
    len = 3;
    r = 2;
    while (len < N) {
        unsigned char v = (unsigned char)((r & 1) ? 2 : 1);
        unsigned char L = s[r];
        unsigned char t;
        for (t = 0; t < L; t++) s[len++] = v;
        r++;
    }
    /* reversed order: letter weight w = 3 - c */
    i = 0;
    while (i < N) {
        j = i + 1;
        k = i;
        while (j < N) {
            int x = 3 - s[k], y = 3 - s[j];
            if (x > y) break;
            if (x < y) k = i; else k++;
            j++;
        }
        while (i <= k) {
            i += j - k;
            cnt++;
        }
    }
    free(s);
    return (seq_t)cnt;
}
