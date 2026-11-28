/*
 * A189659  Positions of 1 in A064990; complement of A189658.
 * https://oeis.org/A189659
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k+1 where k is the n-th number whose base-3 expansion has
 *            an odd number of 2's (positions of 1 in A064990, offset 1);
 *            computed by digit-by-digit ranking
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t r = (seq_t)n - 1;
    seq_t P = 1;
    /* numbers below 3^j with odd count of 2s: (3^j-1)/2 */
    while ((P - 1) / 2 <= r)
        P *= 3;
    int need = 1;
    seq_t res = 0;
    while (P > 1) {
        P /= 3;
        for (int d = 0; d < 3; d++) {
            int q = need ^ (d == 2 ? 1 : 0);
            seq_t cnt = q ? (P - 1) / 2 : (P + 1) / 2;
            if (r < cnt) {
                res = res * 3 + d;
                need = q;
                break;
            }
            r -= cnt;
        }
    }
    return res + 1;
}
