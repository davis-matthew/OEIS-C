/*
 * A129461  Fourth column (m=3) of triangle A129065.
 * https://oeis.org/A129461
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A129065(n+3, 3), with T(0,0)=1, T(r,m) = T(r-1,m-1) +
 *            2*(r-1)^2*T(r-1,m) - (r-1)^2*(r-2)^2*T(r-2,m), T(r,m)=0 for m<0
 *            or m>r
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 5, u64 n <= 10, u128 n <= 18,
 *            big any n
 * Validated: full, pass, 246 terms through n = 245 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

seq_t a(idx_t n) {
    idx_t r = n + 3;
    seq_t p2[4], p1[4], cu[4];
    for (int j = 0; j < 4; j++) {
        p2[j] = 0;
        p1[j] = 0;
        cu[j] = 0;
    }
    p1[0] = 1; /* row 0 */
    for (idx_t cur = 1; cur <= r; cur++) {
        seq_t nn = (seq_t)(cur - 1);
        seq_t c1 = 2 * nn * nn;
        seq_t c2 = 0;
        if (cur >= 2) {
            seq_t q = (seq_t)(cur - 2);
            c2 = nn * nn * q * q;
        }
        for (int j = 0; j < 4; j++) {
            seq_t val = 0;
            if (j > 0) val += p1[j - 1];
            val += c1 * p1[j];
            if (cur >= 2) val -= c2 * p2[j];
            cu[j] = val;
        }
        for (int j = 0; j < 4; j++) {
            p2[j] = p1[j];
            p1[j] = cu[j];
        }
    }
    return p1[3];
}
