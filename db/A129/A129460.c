/*
 * A129460  Third column (m=2) of triangle A129065.
 * https://oeis.org/A129460
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A129065(n+2, 2), where T(r,m) = T(r-1,m-1) +
 *            2*(r-1)^2*T(r-1,m) - (r-1)^2*(r-2)^2*T(r-2,m), T(0,0)=1,
 *            T(-1,.)=0; only columns 0..2 are tracked
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 11, u128 n <= 19,
 *            big any n
 * Validated: full, pass, 251 terms through n = 250 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

seq_t a(idx_t n) {
    seq_t p2[3] = {1, 0, 0};  /* row 0 */
    seq_t p1[3] = {0, 1, 0};  /* row 1 */
    seq_t cu[3];
    idx_t target = n + 2;
    for (idx_t cur = 2; cur <= target; cur++) {
        seq_t nn = (seq_t)(cur - 1);
        seq_t mm = (seq_t)(cur - 2);
        seq_t c1 = 2 * nn * nn;
        seq_t c2 = nn * nn * mm * mm;
        for (int j = 0; j < 3; j++) {
            seq_t v = 0;
            if (j > 0) v += p1[j - 1];
            v += c1 * p1[j];
            v -= c2 * p2[j];
            cu[j] = v;
        }
        for (int j = 0; j < 3; j++) {
            p2[j] = p1[j];
            p1[j] = cu[j];
        }
    }
    return p1[2];
}
