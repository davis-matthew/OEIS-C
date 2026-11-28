/*
 * A285667  Positions of 0 in A285666; complement of A286058.
 * https://oeis.org/A285667
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285666, the fixed point of
 *            00->001, 1->010 starting from 00 (computed by iterating the
 *            substitution and scanning)
 * Range:     u8 n <= 180, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

seq_t a(idx_t n)
{
    static unsigned char *s = NULL;
    static idx_t len = 0;
    static idx_t zeros = 0;

    if (s == NULL) {
        s = (unsigned char *)malloc(2);
        s[0] = 0; s[1] = 0;
        len = 2;
        zeros = 2;
    }
    while (len < 2 * n + 20 || zeros < n + 5) {
        unsigned char *t = (unsigned char *)malloc((size_t)(len * 3 + 10));
        idx_t m = 0, i = 0, z = 0;
        while (i < len) {
            if (s[i] == 1) {
                t[m++] = 0; t[m++] = 1; t[m++] = 0;
                z += 2;
                i++;
            } else if (i + 1 < len && s[i + 1] == 0) {
                t[m++] = 0; t[m++] = 0; t[m++] = 1;
                z += 2;
                i += 2;
            } else {
                t[m++] = 0;
                z += 1;
                i++;
            }
        }
        free(s);
        s = t;
        len = m;
        zeros = z;
    }
    {
        idx_t i, cnt = 0;
        for (i = 0; i < len; i++) {
            if (s[i] == 0) {
                cnt++;
                if (cnt == n) return (seq_t)(i + 1);
            }
        }
    }
    return (seq_t)0;
}
