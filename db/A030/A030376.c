/*
 * A030376  Position of n-th 2 in A030373.
 * https://oeis.org/A030376
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in the base-4 Champernowne digit
 *            string A030373 (concatenated base-4 expansions of 1,2,3,...);
 *            computed by scanning integers and counting base-4 digits equal
 *            to 2
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t k = 1;
    idx_t pos = 0;   /* digits consumed before k */
    idx_t cnt = 0;   /* number of 2's seen before k */
    while (1) {
        int dig[40];
        int d = 0;
        idx_t t = k;
        while (t > 0) {
            dig[d++] = (int)(t & 3);
            t >>= 2;
        }
        /* dig[0] is least significant; most significant is dig[d-1] */
        idx_t c = 0;
        for (int i = 0; i < d; ++i) if (dig[i] == 2) ++c;
        if (cnt + c >= n) {
            idx_t need = n - cnt;
            for (int i = d - 1; i >= 0; --i) {
                if (dig[i] == 2) {
                    --need;
                    if (need == 0) {
                        return (seq_t)(pos + (idx_t)(d - i));
                    }
                }
            }
        }
        cnt += c;
        pos += (idx_t)d;
        ++k;
    }
}
