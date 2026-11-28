/*
 * A142716  First differences of A140495.
 * https://oeis.org/A142716
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A140495(n) - A140495(n-1), where A140495 has offset 0:
 *            A140495(0..12) = 0,1,2,3,6,9,12,15,21,27,36,45,63 and A140495(m)
 *            = 3*A140495(m-3) - 3*A140495(m-6) + 3*A140495(m-9) for m >= 13
 * Range:     u8 n <= 23, u16 n <= 43, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    static const unsigned init[13] = {0, 1, 2, 3, 6, 9, 12, 15, 21, 27, 36, 45, 63};
    seq_t w[9];
    for (int k = 0; k < 9; ++k) w[k] = 0;
    for (idx_t i = 0; i <= n; ++i) {
        int s = (int)(i % 9);
        if (i <= 12) {
            w[s] = (seq_t)init[(int)i];
        } else {
            seq_t p3 = w[(int)((i - 3) % 9)];
            seq_t p6 = w[(int)((i - 6) % 9)];
            seq_t p9 = w[s];
            w[s] = ((p3 + p9) - p6) * 3;
        }
    }
    return w[(int)(n % 9)] - w[(int)((n - 1) % 9)];
}
