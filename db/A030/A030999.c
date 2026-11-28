/*
 * A030999  Position of n-th 0 in A030998.
 * https://oeis.org/A030999
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1)=0; otherwise a(n) = position (0-indexed) of the n-th 0 in
 *            the base-7 Champernowne digit string 0,1,...,6,1,0,1,1,...
 *            (A030998); found by scanning the integers k=1,2,... and counting
 *            zero digits
 * Range:     u8 n <= 28, u16 n <= 1001, u32 n <= 1001, u64 n <= 1001,
 *            u128 n <= 1001, big any n
 * Validated: full, pass, 1001 terms through n = 1001 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)0;

    idx_t cnt = 1;      /* zeros found so far (the leading 0 at position 0) */
    idx_t pos = 1;      /* position of the first digit of k */

    for (idx_t k = 1; ; k++) {
        int digs[64];
        int d = 0;
        idx_t m = k;
        while (m > 0) {
            digs[d++] = (int)(m % 7);
            m /= 7;
        }
        /* digs[d-1] is the most significant digit */
        for (int i = 0; i < d; i++) {
            if (digs[d - 1 - i] == 0) {
                cnt++;
                if (cnt == n)
                    return (seq_t)(pos + (idx_t)i);
            }
        }
        pos += (idx_t)d;
    }
}
